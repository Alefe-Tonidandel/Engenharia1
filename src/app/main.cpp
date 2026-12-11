/**
 * @file main.cpp
 * @brief Ponto de montagem (composition root) do Bom-Preco
 * @details Unico lugar que junta as tres camadas: cria os objetos pela
 *          Fabrica, injeta o Banco (acessoDados) nos servicos (logicaNegocio)
 *          e os servicos nas telas (apresentacao). Nenhuma camada cria
 *          objetos das outras.
 */
#include <memory>
#include <QApplication>
#include "fabrica_impl.h"
#include "data.h"
#include "dinheiro.h"
#include "janela_principal.h"

namespace {
/**
 * @brief Coloca no banco os dados de demonstracao (Tabelas 3 e 4 do Sprint 2)
 * @details Provisorio: na Fase 2 os dados passam a vir do SQLite.
 */
void popularDemonstracao(Fabrica& fabrica, Banco& banco) {
    Relogio::fixar(Data(2026, 10, 26));
    std::unique_ptr<Usuario> uGestor(fabrica.criarUsuario(10, "Rafael Lima", Perfil::GestorRede, 0));
    std::unique_ptr<Sessao> gestor(fabrica.criarSessao(*uGestor));
    std::unique_ptr<ServicoCadastros> cadastros(fabrica.criarServicoCadastros(*gestor, banco));
    DadosProduto produtos[] = {
        {"BP-1265", "Tomate italiano (kg)", "Hortifruti", Dinheiro::reais(8.40),  20},
        {"BP-0501", "Arroz branco 5 kg",    "Mercearia",  Dinheiro::reais(22.00), 40},
        {"BP-0720", "Leite integral 1 L",   "Laticinios", Dinheiro::reais(3.60),  60}};
    for (const DadosProduto& d : produtos) cadastros->cadastrarProduto(d);
    cadastros->definirPrecoPadrao("BP-1265", Dinheiro::reais(11.20));
    cadastros->definirPrecoPadrao("BP-0501", Dinheiro::reais(26.90));
    cadastros->definirPrecoPadrao("BP-0720", Dinheiro::reais(4.49));

    std::unique_ptr<Usuario> uRepo(fabrica.criarUsuario(21, "Joana Reis", Perfil::RepositorEstoque, 1));
    std::unique_ptr<Sessao> repo(fabrica.criarSessao(*uRepo));
    std::unique_ptr<ServicoEstoque> estoque(fabrica.criarServicoEstoque(*repo, banco));
    estoque->registrarEntrada("BP-1265", 30, Data(2026, 10, 30));
    estoque->registrarEntrada("BP-1265", 50, Data(2026, 11, 5));
    estoque->registrarEntrada("BP-0501", 100, Data(2027, 3, 1));
    estoque->registrarEntrada("BP-0720", 40, Data(2026, 12, 15));
}
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // a ordem das declaracoes garante que os servicos sao destruidos antes
    // da sessao e do banco que eles referenciam
    std::unique_ptr<Fabrica> fabrica(new FabricaImpl());
    std::unique_ptr<Banco> banco(fabrica->criarBanco());
    popularDemonstracao(*fabrica, *banco);

    Relogio::fixar(Data(2026, 10, 31));
    std::unique_ptr<Usuario> uGerente(fabrica->criarUsuario(41, "Fernanda Alves", Perfil::GerenteUnidade, 1));
    std::unique_ptr<Sessao> gerente(fabrica->criarSessao(*uGerente));
    std::unique_ptr<ServicoEstoque> estoque(fabrica->criarServicoEstoque(*gerente, *banco));

    JanelaPrincipal janela(*estoque);   // injecao do servico na apresentacao
    janela.show();
    return app.exec();
}
