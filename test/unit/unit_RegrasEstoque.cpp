/**
 * @file unit_RegrasEstoque.cpp
 * @brief Testes unitarios de RegrasEstoque (regra que saiu do Banco)
 */
#include <cassert>
#include "unit_RegrasEstoque.h"
#include "regras_estoque.h"
#include "banco_impl.h"

void unit_RegrasEstoque_saldoValido(void){
    BancoImpl banco;
    banco.adicionarLote(1, "BP-1265", 30, Data(2026, 10, 26), Data(2026, 10, 30));
    banco.adicionarLote(1, "BP-1265", 50, Data(2026, 10, 26), Data(2026, 11, 5));
    assert(RegrasEstoque::saldoValido(banco, 1, "BP-1265", Data(2026, 10, 28)) == 80);   // os dois validos
    assert(RegrasEstoque::saldoValido(banco, 1, "BP-1265", Data(2026, 10, 31)) == 50);   // lote 1 vencido nao conta
    assert(RegrasEstoque::saldoValido(banco, 2, "BP-1265", Data(2026, 10, 28)) == 0);    // outra unidade
}

void run_unit_tests_RegrasEstoque(void){
    unit_RegrasEstoque_saldoValido();
}
