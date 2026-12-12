/**
 * @file funcional_tests.cpp
 * @brief Testes funcionais: os cenarios da secao 4 do Sprint 2, de ponta a ponta
 * @details Os testes so conhecem INTERFACES. Toda a montagem passa pela
 *          Abstract Factory que a aplicacao.dll entrega (novaFabricaMemoria e
 *          novaFabricaSQLite): o Banco, os Usuarios, as Sessoes e os servicos
 *          sao criados pela fabrica e usados por Banco, Sessao, ServicoCadastros
 *          e ServicoEstoque. Nenhuma classe concreta das camadas de logica e de
 *          dados e incluida aqui.
 */
#include <cassert>
#include <iostream>
#include <memory>
#include <string>
#include "funcional_tests.h"
#include "aplicacao.h"

namespace {

/**
 * @brief Um usuario operando o sistema
 * @details Usuario, sessao e servicos criados pela fabrica, como a
 *          apresentacao faz quando alguem escolhe "Operando como".
 */
struct Operador {
    std::unique_ptr<Usuario>          usuario;   ///< quem opera
    std::unique_ptr<Sessao>           sessao;    ///< sessao do usuario
    std::unique_ptr<ServicoCadastros> cadastros; ///< servico de cadastros da sessao
    std::unique_ptr<ServicoEstoque>   estoque;   ///< servico de estoque da sessao

    /**
     * @brief Cria o usuario, a sessao e os servicos pela fabrica
     * @param f       fabrica da familia em teste
     * @param b       banco usado pelos servicos
     * @param id      id do usuario
     * @param nome    nome do usuario
     * @param perfil  perfil de acesso
     * @param unidade unidade do usuario (0 = rede)
     */
    Operador(Fabrica& f, Banco& b, int id, const std::string& nome, Perfil perfil, int unidade)
        : usuario(f.criarUsuario(id, nome, perfil, unidade)),
          sessao(f.criarSessao(*usuario)),
          cadastros(f.criarServicoCadastros(*sessao, b)),
          estoque(f.criarServicoEstoque(*sessao, b)) {}
};

/**
 * @brief Soma os saldos dos lotes ainda validos de um produto numa unidade
 * @details Feita so com as interfaces Banco e LoteEstoque, para conferir o
 *          que os servicos gravaram.
 * @param banco   banco consultado
 * @param unidade unidade dos lotes
 * @param codigo  codigo do produto
 * @param hoje    data de referencia
 * @return quantidade valida
 */
int saldoValido(const Banco& banco, int unidade, const std::string& codigo, const Data& hoje) {
    int total = 0;
    for (int i = 0; i < banco.quantidadeLotes(); ++i) {
        const LoteEstoque& l = banco.lote(i);
        if (l.idUnidade() == unidade && l.codigoProduto() == codigo && !l.vencido(hoje))
            total += l.saldo();
    }
    return total;
}

/**
 * @brief Monta o catalogo da Tabela 3 do Sprint 2 (pelo Gestor da Rede)
 * @param fabrica fabrica da familia em teste
 * @param banco   banco a preencher
 */
void montarCatalogo(Fabrica& fabrica, Banco& banco) {
    Operador gestor(fabrica, banco, 10, "Rafael Lima", Perfil::GestorRede, 0);
    ServicoCadastros& cad = *gestor.cadastros;
    DadosProduto d[] = {
        {"BP-1265", "Tomate italiano (kg)", "Hortifruti", Dinheiro::reais(8.40),  20},
        {"BP-0501", "Arroz branco 5 kg",    "Mercearia",  Dinheiro::reais(22.00), 40},
        {"BP-0720", "Leite integral 1 L",   "Laticinios", Dinheiro::reais(3.60),  60},
        {"BP-0999", "Feijao preto 1 kg",    "Mercearia",  Dinheiro::reais(6.80),  30}};
    for (int i = 0; i < 4; ++i) cad.cadastrarProduto(d[i]);
    cad.definirPrecoPadrao("BP-1265", Dinheiro::reais(11.20));
    cad.definirPrecoPadrao("BP-0501", Dinheiro::reais(26.90));
    cad.definirPrecoPadrao("BP-0720", Dinheiro::reais(4.49));   // BP-0999 fica sem preco
}

/**
 * @brief Registra os lotes da Tabela 4 (unidade 1, entrada em 26/10/2026)
 * @param fabrica fabrica da familia em teste
 * @param banco   banco a preencher
 */
void montarLotes(Fabrica& fabrica, Banco& banco) {
    Relogio::fixar(Data(2026, 10, 26));
    Operador repo(fabrica, banco, 21, "Joana Reis", Perfil::RepositorEstoque, 1);
    ServicoEstoque& estoque = *repo.estoque;
    estoque.registrarEntrada("BP-1265", 30, Data(2026, 10, 30));   // lote 1
    estoque.registrarEntrada("BP-1265", 50, Data(2026, 11, 5));    // lote 2
    estoque.registrarEntrada("BP-0501", 100, Data(2027, 3, 1));    // lote 3
    estoque.registrarEntrada("BP-0720", 40, Data(2026, 12, 15));   // lote 4
}

}  // namespace

// ============ Funcional 1: Gestor da Rede ============
void cadastroFuncionalTest() {
    std::unique_ptr<Fabrica> fabrica(novaFabricaMemoria());
    std::unique_ptr<Banco> b(fabrica->criarBanco());
    Banco& banco = *b;
    Operador gestor(*fabrica, banco, 10, "Rafael Lima", Perfil::GestorRede, 0);
    ServicoCadastros& cad = *gestor.cadastros;

    // cadastrar: produto entra sem preco
    DadosProduto tomate = {"BP-1265", "Tomate italiano (kg)", "Hortifruti",
                           Dinheiro::reais(8.40), 20};
    Resultado<const Produto*> r = cad.cadastrarProduto(tomate);
    assert(r.ok());
    assert(!r.valor->temPreco());
    assert(banco.buscarProduto("BP-1265") != nullptr);

    // cadastros recusados
    assert(cad.cadastrarProduto(tomate).erro == Erro::Duplicado);
    DadosProduto semNome = {"BP-7", "", "Mercearia", Dinheiro::reais(3.0), 10};
    assert(cad.cadastrarProduto(semNome).erro == Erro::CampoVazio);
    DadosProduto custoNeg = {"BP-8", "X", "Mercearia", Dinheiro::reais(-1.0), 10};
    assert(cad.cadastrarProduto(custoNeg).erro == Erro::CustoInvalido);
    DadosProduto minNeg = {"BP-9", "Y", "Mercearia", Dinheiro::reais(3.0), -5};
    assert(cad.cadastrarProduto(minNeg).erro == Erro::QuantidadeInvalida);
    assert(banco.buscarProduto("BP-7") == nullptr);    // nada foi criado

    Operador op(*fabrica, banco, 31, "Pedro Alves", Perfil::OperadorCaixa, 1);
    ServicoCadastros& cadOp = *op.cadastros;
    assert(cadOp.cadastrarProduto(tomate).erro == Erro::AcessoNegado);

    // preco padrao
    assert(cad.definirPrecoPadrao("BP-1265", Dinheiro::reais(11.20)).ok());
    assert(banco.buscarProduto("BP-1265")->preco() == Dinheiro::reais(11.20));

    // precos recusados: o preco anterior continua
    assert(cad.definirPrecoPadrao("BP-1265", Dinheiro::reais(7.00)).erro
           == Erro::PrecoAbaixoDoCusto);
    assert(cad.definirPrecoPadrao("BP-1265", Dinheiro::reais(0.00)).erro
           == Erro::PrecoAbaixoDoCusto);
    assert(cad.definirPrecoPadrao("BP-0000", Dinheiro::reais(5.00)).erro
           == Erro::NaoEncontrado);
    assert(cadOp.definirPrecoPadrao("BP-1265", Dinheiro::reais(9.90)).erro
           == Erro::AcessoNegado);
    assert(banco.buscarProduto("BP-1265")->preco() == Dinheiro::reais(11.20));

    // atualizar o preco
    assert(cad.definirPrecoPadrao("BP-1265", Dinheiro::reais(12.00)).ok());
    assert(banco.buscarProduto("BP-1265")->preco() == Dinheiro::reais(12.00));

    ServicoEstoque& estGestor = *gestor.estoque;
    FiltroEstoque fSemUnidade;
    assert(estGestor.consultarEstoque(fSemUnidade).erro == Erro::UnidadeNaoInformada);
    FiltroEstoque fUnidade1;
    fUnidade1.idUnidade = 1;
    auto cCad = estGestor.consultarEstoque(fUnidade1);
    assert(cCad.ok() && cCad.valor.size() == 1);
    assert(cCad.valor[0].codigoProduto() == "BP-1265");

    std::cout << "  cadastroFuncionalTest OK\n";
}

// ============ Funcional 2: Repositor de Estoque ============
void entradaFuncionalTest() {
    std::unique_ptr<Fabrica> fabrica(novaFabricaMemoria());
    std::unique_ptr<Banco> b(fabrica->criarBanco());
    Banco& banco = *b;
    montarCatalogo(*fabrica, banco);
    Relogio::fixar(Data(2026, 10, 26));

    Operador repo(*fabrica, banco, 21, "Joana Reis", Perfil::RepositorEstoque, 1);
    ServicoEstoque& estoque = *repo.estoque;

    // lote 1 e lote 2 do mesmo produto
    Resultado<const LoteEstoque*> l1 = estoque.registrarEntrada("BP-1265", 30, Data(2026, 10, 30));
    assert(l1.ok() && l1.valor->id() == 1 && l1.valor->saldo() == 30);
    assert(l1.valor->idUnidade() == 1);                     // unidade vem da sessao
    assert(saldoValido(banco, 1, "BP-1265", Relogio::hoje()) == 30);

    Resultado<const LoteEstoque*> l2 = estoque.registrarEntrada("BP-1265", 50, Data(2026, 11, 5));
    assert(l2.ok() && l2.valor->id() == 2);
    assert(saldoValido(banco, 1, "BP-1265", Relogio::hoje()) == 80);   // 2 lotes

    Resultado<const LoteEstoque*> l4 = estoque.registrarEntrada("BP-0720", 40, Data(2026, 12, 15));
    assert(l4.ok() && saldoValido(banco, 1, "BP-0720", Relogio::hoje()) == 40);

    // entradas recusadas: nenhum lote novo
    int antes = banco.quantidadeLotes();
    assert(estoque.registrarEntrada("BP-1265", 10, Data(2026, 10, 20)).erro == Erro::ValidadeVencida);
    assert(estoque.registrarEntrada("BP-1265", 0,  Data(2026, 11, 5)).erro  == Erro::QuantidadeInvalida);
    assert(estoque.registrarEntrada("BP-0000", 10, Data(2026, 11, 5)).erro  == Erro::NaoEncontrado);

    Operador op(*fabrica, banco, 31, "Pedro Alves", Perfil::OperadorCaixa, 1);
    ServicoEstoque& estOp = *op.estoque;
    assert(estOp.registrarEntrada("BP-1265", 5, Data(2026, 12, 1)).erro == Erro::AcessoNegado);
    assert(banco.quantidadeLotes() == antes);

    // o Gerente da unidade tambem pode registrar entrada (na propria unidade)
    Operador ger(*fabrica, banco, 41, "Fernanda Alves", Perfil::GerenteUnidade, 1);
    assert(ger.estoque->registrarEntrada("BP-0501", 100, Data(2027, 3, 1)).ok());

    FiltroEstoque fRepo;
    auto cRepo = estoque.consultarEstoque(fRepo);
    assert(cRepo.ok());
    for (size_t i = 0; i < cRepo.valor.size(); ++i) {
        if (cRepo.valor[i].codigoProduto() == "BP-0720") {
            assert(cRepo.valor[i].quantidade() == 40);
            assert(cRepo.valor[i].estoqueMinimo() == 60);
            assert(cRepo.valor[i].abaixoDoMinimo());
        }
    }
    FiltroEstoque fOutraUnidade;
    fOutraUnidade.idUnidade = 2;
    assert(estoque.consultarEstoque(fOutraUnidade).erro == Erro::AcessoNegado);

    std::cout << "  entradaFuncionalTest OK\n";
}

// ============ Funcional 3: Operador de Caixa ============
void vendaFuncionalTest() {
    std::unique_ptr<Fabrica> fabrica(novaFabricaMemoria());
    std::unique_ptr<Banco> b(fabrica->criarBanco());
    Banco& banco = *b;
    montarCatalogo(*fabrica, banco);
    montarLotes(*fabrica, banco);

    Operador op(*fabrica, banco, 31, "Pedro Alves", Perfil::OperadorCaixa, 1);
    ServicoEstoque& caixa = *op.estoque;

    Relogio::fixar(Data(2026, 10, 28));
    Resultado<const Venda*> v1 = caixa.registrarVenda("BP-1265", 2);
    assert(v1.ok());
    assert(v1.valor->valorTotal() == Dinheiro::reais(22.40));
    assert(banco.buscarLote(1)->saldo() == 28 && banco.buscarLote(2)->saldo() == 50);

    Relogio::fixar(Data(2026, 10, 31));
    Resultado<const Venda*> v2 = caixa.registrarVenda("BP-1265", 2);
    assert(v2.ok() && v2.valor->valorTotal() == Dinheiro::reais(22.40));
    assert(banco.buscarLote(1)->saldo() == 28);
    assert(banco.buscarLote(2)->saldo() == 48);

    int vendas = banco.quantidadeVendas();
    assert(caixa.registrarVenda("BP-1265", 60).erro == Erro::EstoqueInsuficiente);
    assert(banco.buscarLote(2)->saldo() == 48);

    Resultado<const Venda*> v3 = caixa.registrarVenda("BP-1265", 40);
    assert(v3.ok() && v3.valor->valorTotal() == Dinheiro::reais(448.00));
    assert(banco.buscarLote(2)->saldo() == 8 && banco.buscarLote(1)->saldo() == 28);
    assert(banco.quantidadeVendas() == vendas + 1);

    vendas = banco.quantidadeVendas();
    assert(caixa.registrarVenda("BP-1265", 0).erro == Erro::QuantidadeInvalida);
    assert(caixa.registrarVenda("BP-0999", 1).erro == Erro::ProdutoSemPreco);
    assert(caixa.registrarVenda("BP-0000", 1).erro == Erro::NaoEncontrado);

    Operador repo(*fabrica, banco, 21, "Joana Reis", Perfil::RepositorEstoque, 1);
    assert(repo.estoque->registrarVenda("BP-1265", 1).erro == Erro::AcessoNegado);

    Operador op2(*fabrica, banco, 32, "Lucas Melo", Perfil::OperadorCaixa, 2);
    assert(op2.estoque->registrarVenda("BP-1265", 1).erro == Erro::EstoqueInsuficiente);
    assert(banco.quantidadeVendas() == vendas);

    FiltroEstoque fVenda;
    fVenda.idUnidade = 1;
    fVenda.categoria = "Hortifruti";
    assert(caixa.consultarEstoque(fVenda).erro == Erro::AcessoNegado);

    Operador gerVenda(*fabrica, banco, 41, "Fernanda Alves", Perfil::GerenteUnidade, 1);
    auto cVendaGer = gerVenda.estoque->consultarEstoque(fVenda);
    assert(cVendaGer.ok() && cVendaGer.valor.size() == 1);
    assert(cVendaGer.valor[0].quantidade() == 8);
    assert(cVendaGer.valor[0].quantidadeVencida() == 28);
    assert(cVendaGer.valor[0].temValidade());
    assert(cVendaGer.valor[0].validadeMaisProxima() == Data(2026, 11, 5));

    std::cout << "  vendaFuncionalTest OK\n";
}

// ============ Funcional 4: o mesmo fluxo sobre o SQLite (fabrica SQLite) ============
void sqliteFuncionalTest() {
    std::unique_ptr<Fabrica> fabrica(novaFabricaSQLite(":memory:"));
    std::unique_ptr<Banco> banco(fabrica->criarBanco());
    assert(popularDadosIniciais(*fabrica, *banco));

    // sessao e servicos criados pela fabrica, como na aplicacao
    std::unique_ptr<Sessao> gerente(fabrica->criarSessao(*banco->buscarUsuario(41)));
    std::unique_ptr<ServicoEstoque> estoque(fabrica->criarServicoEstoque(*gerente, *banco));
    Resultado<const Venda*> v = estoque->registrarVenda("BP-1265", 35);   // 30 do 1o lote + 5 do 2o
    assert(v.ok() && v.valor->valorTotal() == Dinheiro::reais(392.00));
    assert(estoque->registrarVenda("BP-0999", 1).erro == Erro::ProdutoSemPreco);

    Resultado<std::shared_ptr<const ComponenteCatalogo> > arvore = estoque->consultarCatalogo(FiltroEstoque());
    assert(arvore.ok() && arvore.valor->nome() == "Unidade 1");
    assert(arvore.valor->quantidadeValida() == 45 + 100 + 40);

    // o que esta gravado no SQLite: um Banco novo, criado pela fabrica, rele
    // as tabelas pelos mappers (nao vem da memoria do primeiro)
    std::unique_ptr<Banco> relido(fabrica->criarBanco());
    assert(relido->quantidadeVendas() == 1);
    assert(relido->buscarLote(1)->saldo() == 0 && relido->buscarLote(2)->saldo() == 45);

    std::cout << "  sqliteFuncionalTest OK\n";
}
