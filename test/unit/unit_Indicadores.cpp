/**
 * @file unit_Indicadores.cpp
 * @brief Testes unitarios da classe Indicadores
 *
 * Valores da unidade 1 em 31/10/2026, nos cenarios da Sprint 2: 4 produtos,
 * 1 em ruptura (o feijao), 28 tomates vencidos (custo 8,40), vendas de
 * 2 + 2 + 40 tomates (R$ 492,80, custo R$ 369,60) e estoque medio de R$ 1.323,20.
 */
#include <cassert>
#include <cmath>
#include "unit_Indicadores.h"
#include "indicadores.h"

// os indicadores da unidade 1 descritos acima
static Indicadores unidade1() {
    return Indicadores(4, 1, 28, Dinheiro::reais(235.20), Dinheiro::reais(492.80),
                       Dinheiro::reais(369.60), Dinheiro::reais(1323.20));
}

static bool quase(double a, double b) { return std::fabs(a - b) < 1e-9; }

void unit_Indicadores_construtor(void){
    Indicadores vazio;                                // tudo zerado
    assert(vazio.totalProdutos() == 0 && vazio.quantidadeVencida() == 0);
    assert(vazio.valorVendido() == Dinheiro() && vazio.estoqueMedio() == Dinheiro());

    Indicadores i = unidade1();
    assert(i.totalProdutos() == 4 && i.produtosEmRuptura() == 1);
    assert(i.quantidadeVencida() == 28 && i.valorVencido() == Dinheiro::reais(235.20));
    assert(i.valorVendido() == Dinheiro::reais(492.80));
    assert(i.custoVendido() == Dinheiro::reais(369.60));
    assert(i.estoqueMedio() == Dinheiro::reais(1323.20));
}

void unit_Indicadores_copyConstrutor(void){
    Indicadores original = unidade1();
    Indicadores copia(original);
    assert(copia.totalProdutos() == 4 && copia.produtosEmRuptura() == 1);
    assert(copia.valorVendido() == Dinheiro::reais(492.80));
    assert(copia.estoqueMedio() == Dinheiro::reais(1323.20));
}

void unit_Indicadores_operatorAtribuicao(void){
    Indicadores i;
    i = unidade1();
    assert(i.quantidadeVencida() == 28 && i.custoVendido() == Dinheiro::reais(369.60));
    i = i;                                            // auto-atribuicao nao estraga
    assert(i.totalProdutos() == 4);
}

void unit_Indicadores_destrutor(void){
    Indicadores* i = new Indicadores(unidade1());
    delete i;                                         // nao pode dar erro
}

void unit_Indicadores_totalProdutos(void){
    assert(unidade1().totalProdutos() == 4);          // os 4 produtos da Tabela 3
}

void unit_Indicadores_produtosEmRuptura(void){
    assert(unidade1().produtosEmRuptura() == 1);      // o feijao, sem nenhum lote
}

void unit_Indicadores_taxaRuptura(void){
    assert(quase(unidade1().taxaRuptura(), 0.25));    // 1 de 4 = 25%
    assert(quase(Indicadores().taxaRuptura(), 0.0));  // sem produtos: 0, sem dividir por 0
}

void unit_Indicadores_quantidadeVencida(void){
    assert(unidade1().quantidadeVencida() == 28);     // sobra do lote 1, vencido em 31/10
}

void unit_Indicadores_valorVencido(void){
    assert(unidade1().valorVencido() == Dinheiro::reais(235.20));   // 28 x 8,40
}

void unit_Indicadores_valorVendido(void){
    assert(unidade1().valorVendido() == Dinheiro::reais(492.80));   // 44 x 11,20
}

void unit_Indicadores_custoVendido(void){
    assert(unidade1().custoVendido() == Dinheiro::reais(369.60));   // 44 x 8,40
}

void unit_Indicadores_lucro(void){
    assert(unidade1().lucro() == Dinheiro::reais(123.20));          // 492,80 - 369,60
    assert(Indicadores().lucro() == Dinheiro());
}

void unit_Indicadores_margem(void){
    assert(quase(unidade1().margem(), 0.25));         // 123,20 / 492,80 = 25%
    assert(quase(Indicadores().margem(), 0.0));       // sem vendas: 0, sem dividir por 0
}

void unit_Indicadores_estoqueMedio(void){
    assert(unidade1().estoqueMedio() == Dinheiro::reais(1323.20));
}

void unit_Indicadores_giro(void){
    assert(quase(unidade1().giro(), 369.60 / 1323.20));
    assert(quase(Indicadores().giro(), 0.0));         // estoque medio zero: 0
}

void run_unit_tests_Indicadores(void){
    unit_Indicadores_construtor();
    unit_Indicadores_copyConstrutor();
    unit_Indicadores_operatorAtribuicao();
    unit_Indicadores_destrutor();
    unit_Indicadores_totalProdutos();
    unit_Indicadores_produtosEmRuptura();
    unit_Indicadores_taxaRuptura();
    unit_Indicadores_quantidadeVencida();
    unit_Indicadores_valorVencido();
    unit_Indicadores_valorVendido();
    unit_Indicadores_custoVendido();
    unit_Indicadores_lucro();
    unit_Indicadores_margem();
    unit_Indicadores_estoqueMedio();
    unit_Indicadores_giro();
}
