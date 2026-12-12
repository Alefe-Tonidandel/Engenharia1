/**
 * @file unit_ConexaoBanco.cpp
 * @brief Testes unitarios do Singleton ConexaoBanco
 */
#include <cassert>
#include <type_traits>
#include <QSqlQuery>
#include "unit_ConexaoBanco.h"
#include "conexao_banco.h"
#include "erro_persistencia.h"

void unit_ConexaoBanco_instanciaUnica(void){
    ConexaoBanco& a = ConexaoBanco::instancia();
    ConexaoBanco& b = ConexaoBanco::instancia();
    assert(&a == &b);                                           // um unico objeto
    static_assert(!std::is_copy_constructible<ConexaoBanco>::value, "Singleton nao copia");
    static_assert(!std::is_default_constructible<ConexaoBanco>::value, "construtor privado");
}

void unit_ConexaoBanco_abrirCriaEsquema(void){
    ConexaoBanco& c = ConexaoBanco::instancia();
    c.abrir(":memory:");
    assert(c.aberta() && c.caminho() == ":memory:");
    QSqlQuery q(c.banco());
    assert(q.exec("SELECT count(*) FROM sqlite_master WHERE type = 'table' AND name IN "
                  "('produtos', 'usuarios', 'lotes', 'vendas')"));
    assert(q.next() && q.value(0).toInt() == 4);
    c.abrir(":memory:");                                        // reabrir troca a conexao
    assert(c.aberta());
    c.fechar();
}

void unit_ConexaoBanco_fechar(void){
    ConexaoBanco& c = ConexaoBanco::instancia();
    c.abrir(":memory:");
    c.fechar();
    assert(!c.aberta());
    c.fechar();                                                 // fechar de novo nao da erro
    bool lancou = false;
    try { c.banco(); } catch (const ErroPersistencia&) { lancou = true; }
    assert(lancou);                                             // sem conexao aberta
}

void run_unit_tests_ConexaoBanco(void){
    unit_ConexaoBanco_instanciaUnica();
    unit_ConexaoBanco_abrirCriaEsquema();
    unit_ConexaoBanco_fechar();
}
