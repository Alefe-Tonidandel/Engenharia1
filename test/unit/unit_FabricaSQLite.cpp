/**
 * @file unit_FabricaSQLite.cpp
 * @brief Testes unitarios da familia SQLite da Abstract Factory
 */
#include <cassert>
#include <memory>
#include "unit_FabricaSQLite.h"
#include "fabrica_sqlite.h"
#include "fabrica_memoria.h"
#include "aplicacao.h"
#include "banco_sqlite.h"
#include "banco_impl.h"
#include "conexao_banco.h"
#include "servico_estoque_impl.h"

void unit_FabricaSQLite_familia(void){
    FabricaSQLite sqlite(":memory:");
    FabricaMemoria memoria;
    // a mesma interface, familias diferentes
    Fabrica* fabricas[] = {&sqlite, &memoria};
    std::unique_ptr<Banco> b0(fabricas[0]->criarBanco());
    std::unique_ptr<Banco> b1(fabricas[1]->criarBanco());
    assert(dynamic_cast<BancoSQLite*>(b0.get()) != nullptr);
    assert(dynamic_cast<BancoImpl*>(b1.get()) != nullptr);
    // os servicos sao os mesmos nas duas familias
    std::unique_ptr<Usuario> u(sqlite.criarUsuario(21, "Joana Reis", Perfil::RepositorEstoque, 1));
    std::unique_ptr<Sessao> s(sqlite.criarSessao(*u));
    std::unique_ptr<ServicoEstoque> e(sqlite.criarServicoEstoque(*s, *b0));
    assert(dynamic_cast<ServicoEstoqueImpl*>(e.get()) != nullptr);
}

void unit_FabricaSQLite_conexao(void){
    {
        FabricaSQLite* f = new FabricaSQLite(":memory:");
        assert(ConexaoBanco::instancia().aberta());
        FabricaSQLite copia(*f);                        // usa o mesmo banco
        assert(copia.caminho() == ":memory:");
        delete f;                                       // ainda ha uma copia...
        assert(ConexaoBanco::instancia().aberta());     // ...entao o banco continua aberto
        FabricaSQLite outra(":memory:");
        outra = copia;                                  // atribuicao nao abre nem fecha
        assert(ConexaoBanco::instancia().aberta());
    }
    assert(!ConexaoBanco::instancia().aberta());        // a ultima fabrica fechou

    bool lancou = false;
    try { FabricaSQLite invalida("/caminho/que/nao/existe/x.db"); }
    catch (const ErroPersistencia&) { lancou = true; }
    assert(lancou);
}

void unit_FabricaSQLite_dadosIniciais(void){
    FabricaSQLite f(":memory:");
    std::unique_ptr<Banco> banco(f.criarBanco());
    assert(popularDadosIniciais(f, *banco));
    assert(!popularDadosIniciais(f, *banco));           // so na primeira vez
    assert(banco->quantidadeUsuarios() == 5 && banco->quantidadeProdutos() == 4);
    assert(banco->quantidadeLotes() == 4);
    assert(!banco->buscarProduto("BP-0999")->temPreco());
    const Usuario* gerente = banco->buscarUsuario(41);
    assert(gerente && gerente->perfil() == Perfil::GerenteUnidade && gerente->idUnidade() == 1);
}

void run_unit_tests_FabricaSQLite(void){
    unit_FabricaSQLite_familia();
    unit_FabricaSQLite_conexao();
    unit_FabricaSQLite_dadosIniciais();
}
