/**
 * @file regras_estoque.cpp
 * @brief Implementacao de RegrasEstoque
 */
#include "regras_estoque.h"

int RegrasEstoque::saldoValido(const Banco& banco, int idUnidade,
                               const std::string& codigoProduto, const Data& hoje) {
    int total = 0;
    for (int i = 0; i < banco.quantidadeLotes(); ++i) {
        const LoteEstoque& l = banco.lote(i);
        if (l.idUnidade() == idUnidade && l.codigoProduto() == codigoProduto
            && !l.vencido(hoje))
            total += l.saldo();
    }
    return total;
}
