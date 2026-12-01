/**
 * @file unit_FabricaImpl.cpp
 * @brief Testes unitarios da classe FabricaImpl
 */
#include <cassert>
#include "unit_FabricaImpl.h"
#include "../../src/fabrica_impl.h"
#include "../../src/banco_impl.h"
#include "../../src/usuario_impl.h"
#include "../../src/sessao_impl.h"
#include "../../src/servico_cadastros_impl.h"
#include "../../src/servico_estoque_impl.h"

void unit_FabricaImpl_construtor(void){
    FabricaImpl f;
    Banco* b = f.criarBanco();                        // a fabrica criada ja funciona
    assert(b != nullptr);
    delete b;
}

void unit_FabricaImpl_copyConstrutor(void){
    FabricaImpl original;
    FabricaImpl copia(original);
    assert(copia.refCount() == 2);                    // handle/body: corpo compartilhado
    Banco* b = copia.criarBanco();                    // a copia cria a mesma familia
    assert(dynamic_cast<BancoImpl*>(b) != nullptr);
    delete b;
}

void unit_FabricaImpl_operatorAtribuicao(void){
    FabricaImpl original;
    FabricaImpl f;
    f = original;
    assert(f.refCount() == 2 && original.refCount() == 2);
    f = f;                                            // auto-atribuicao nao estraga
    assert(f.refCount() == 2);
    Banco* b = f.criarBanco();
    assert(dynamic_cast<BancoImpl*>(b) != nullptr);
    delete b;
}

void unit_FabricaImpl_destrutor(void){
    Fabrica* f = new FabricaImpl();                // apagada pela interface
    delete f;                                         // nao pode dar erro
}

void unit_FabricaImpl_criarBanco(void){
    FabricaImpl f;
    Banco* b = f.criarBanco();
    assert(dynamic_cast<BancoImpl*>(b) != nullptr);   // familia em memoria
    assert(b->quantidadeProdutos() == 0);             // comeca vazio
    assert(b->quantidadeLotes() == 0 && b->quantidadeVendas() == 0);
    delete b;
}

void unit_FabricaImpl_criarUsuario(void){
    FabricaImpl f;
    Usuario* joana = f.criarUsuario(21, "Joana Reis", Perfil::RepositorEstoque, 1);
    assert(dynamic_cast<UsuarioImpl*>(joana) != nullptr);
    assert(joana->id() == 21 && joana->nome() == "Joana Reis");
    assert(joana->perfil() == Perfil::RepositorEstoque && joana->idUnidade() == 1);
    delete joana;
}

void unit_FabricaImpl_criarSessao(void){
    FabricaImpl f;
    Usuario* pedro = f.criarUsuario(31, "Pedro Alves", Perfil::OperadorCaixa, 1);
    Sessao* s = f.criarSessao(*pedro);
    delete pedro;                                     // a sessao guarda a propria copia
    assert(dynamic_cast<SessaoImpl*>(s) != nullptr);
    assert(s->usuario().id() == 31 && s->usuario().nome() == "Pedro Alves");
    delete s;
}

void unit_FabricaImpl_criarServicoCadastros(void){
    FabricaImpl f;
    Banco* banco = f.criarBanco();
    Usuario* rafael = f.criarUsuario(10, "Rafael Lima", Perfil::GestorRede, 0);
    Sessao* gestor = f.criarSessao(*rafael);
    ServicoCadastros* c = f.criarServicoCadastros(*gestor, *banco);
    assert(dynamic_cast<ServicoCadastrosImpl*>(c) != nullptr);

    // o servico ficou ligado ao banco recebido (injecao)
    DadosProduto tomate = {"BP-1265", "Tomate italiano (kg)", "Hortifruti",
                           Dinheiro::reais(8.40), 20};
    assert(c->cadastrarProduto(tomate).ok());
    assert(banco->quantidadeProdutos() == 1);

    delete c; delete gestor; delete rafael; delete banco;
}

void unit_FabricaImpl_criarServicoEstoque(void){
    FabricaImpl f;
    Banco* banco = f.criarBanco();
    ProdutoImpl tomate("BP-1265", "Tomate italiano (kg)", "Hortifruti", Dinheiro::reais(8.40), 20);
    banco->adicionarProduto(tomate);
    Usuario* joana = f.criarUsuario(21, "Joana Reis", Perfil::RepositorEstoque, 1);
    Sessao* repo = f.criarSessao(*joana);
    ServicoEstoque* e = f.criarServicoEstoque(*repo, *banco);
    assert(dynamic_cast<ServicoEstoqueImpl*>(e) != nullptr);

    // o servico ficou ligado ao banco recebido (injecao)
    Relogio::fixar(Data(2026, 10, 26));
    assert(e->registrarEntrada("BP-1265", 30, Data(2026, 10, 30)).ok());
    assert(banco->quantidadeLotes() == 1);

    delete e; delete repo; delete joana; delete banco;
}

void run_unit_tests_FabricaImpl(void){
    unit_FabricaImpl_construtor();
    unit_FabricaImpl_copyConstrutor();
    unit_FabricaImpl_operatorAtribuicao();
    unit_FabricaImpl_destrutor();
    unit_FabricaImpl_criarBanco();
    unit_FabricaImpl_criarUsuario();
    unit_FabricaImpl_criarSessao();
    unit_FabricaImpl_criarServicoCadastros();
    unit_FabricaImpl_criarServicoEstoque();
}
