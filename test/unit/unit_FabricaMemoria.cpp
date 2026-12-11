/**
 * @file unit_FabricaMemoria.cpp
 * @brief Testes unitarios da classe FabricaMemoria (familia em memoria da Abstract Factory)
 */
#include <cassert>
#include "unit_FabricaMemoria.h"
#include "fabrica_memoria.h"
#include "banco_impl.h"
#include "usuario_impl.h"
#include "sessao_impl.h"
#include "servico_cadastros_impl.h"
#include "servico_estoque_impl.h"
#include "servico_autenticacao_impl.h"

void unit_FabricaMemoria_construtor(void){
    FabricaMemoria f;
    Banco* b = f.criarBanco();                        // a fabrica criada ja funciona
    assert(b != nullptr);
    delete b;
}

void unit_FabricaMemoria_copyConstrutor(void){
    FabricaMemoria original;
    FabricaMemoria copia(original);
    assert(copia.refCount() == 2);                    // handle/body: corpo compartilhado
    Banco* b = copia.criarBanco();                    // a copia cria a mesma familia
    assert(dynamic_cast<BancoImpl*>(b) != nullptr);
    delete b;
}

void unit_FabricaMemoria_operatorAtribuicao(void){
    FabricaMemoria original;
    FabricaMemoria f;
    f = original;
    assert(f.refCount() == 2 && original.refCount() == 2);
    f = f;                                            // auto-atribuicao nao estraga
    assert(f.refCount() == 2);
    Banco* b = f.criarBanco();
    assert(dynamic_cast<BancoImpl*>(b) != nullptr);
    delete b;
}

void unit_FabricaMemoria_destrutor(void){
    Fabrica* f = new FabricaMemoria();                // apagada pela interface
    delete f;                                         // nao pode dar erro
}

void unit_FabricaMemoria_criarBanco(void){
    FabricaMemoria f;
    Banco* b = f.criarBanco();
    assert(dynamic_cast<BancoImpl*>(b) != nullptr);   // familia em memoria
    assert(b->quantidadeProdutos() == 0);             // comeca vazio
    assert(b->quantidadeLotes() == 0 && b->quantidadeVendas() == 0);
    delete b;
}

void unit_FabricaMemoria_criarUsuario(void){
    FabricaMemoria f;
    Usuario* joana = f.criarUsuario(21, "Joana Reis", Perfil::RepositorEstoque, 1);
    assert(dynamic_cast<UsuarioImpl*>(joana) != nullptr);
    assert(joana->id() == 21 && joana->nome() == "Joana Reis");
    assert(joana->perfil() == Perfil::RepositorEstoque && joana->idUnidade() == 1);
    delete joana;
}

void unit_FabricaMemoria_criarSessao(void){
    FabricaMemoria f;
    Usuario* pedro = f.criarUsuario(31, "Pedro Alves", Perfil::OperadorCaixa, 1);
    Sessao* s = f.criarSessao(*pedro);
    delete pedro;                                     // a sessao guarda a propria copia
    assert(dynamic_cast<SessaoImpl*>(s) != nullptr);
    assert(s->usuario().id() == 31 && s->usuario().nome() == "Pedro Alves");
    delete s;
}

void unit_FabricaMemoria_criarServicoCadastros(void){
    FabricaMemoria f;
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

void unit_FabricaMemoria_criarServicoEstoque(void){
    FabricaMemoria f;
    Banco* banco = f.criarBanco();
    DadosProduto tomate = {"BP-1265", "Tomate italiano (kg)", "Hortifruti", Dinheiro::reais(8.40), 20};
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

void unit_FabricaMemoria_criarServicoAutenticacao(void){
    FabricaMemoria f;
    Banco* banco = f.criarBanco();
    ServicoAutenticacao* a = f.criarServicoAutenticacao(*banco);
    assert(dynamic_cast<ServicoAutenticacaoImpl*>(a) != nullptr);
    assert(a->entrar("ninguem", "x").erro == Erro::CredenciaisInvalidas);   // banco vazio
    delete a; delete banco;
}

void run_unit_tests_FabricaMemoria(void){
    unit_FabricaMemoria_construtor();
    unit_FabricaMemoria_copyConstrutor();
    unit_FabricaMemoria_operatorAtribuicao();
    unit_FabricaMemoria_destrutor();
    unit_FabricaMemoria_criarBanco();
    unit_FabricaMemoria_criarUsuario();
    unit_FabricaMemoria_criarSessao();
    unit_FabricaMemoria_criarServicoCadastros();
    unit_FabricaMemoria_criarServicoEstoque();
    unit_FabricaMemoria_criarServicoAutenticacao();
}
