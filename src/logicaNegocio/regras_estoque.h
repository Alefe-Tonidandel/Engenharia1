/**
 * @file regras_estoque.h
 * @brief Regras de calculo do estoque que pertencem a camada de logica
 */
#ifndef REGRAS_ESTOQUE_H
#define REGRAS_ESTOQUE_H

#include <string>
#include "logica_global.h"
#include "banco.h"
#include "data.h"

/**
 * @brief Regras de negocio sobre os lotes guardados no Banco
 * @details Antes ficavam dentro do Banco (Banco::saldoValido), o que colocava
 *          regra de negocio na camada de acesso a dados. Agora o Banco so
 *          guarda e devolve os lotes, e a decisao do que e "valido" fica aqui.
 *          Classe so com membros estaticos: nao pode ser instanciada.
 */
class LOGICA_API RegrasEstoque {
public:
    /**
     * @brief Soma dos saldos dos lotes ainda validos de um produto numa unidade
     * @param banco         repositorio com os lotes
     * @param idUnidade     unidade consultada
     * @param codigoProduto codigo do produto
     * @param hoje          data de referencia (lote vale ate o dia da validade)
     * @return quantidade disponivel para venda
     */
    static int saldoValido(const Banco& banco, int idUnidade,
                           const std::string& codigoProduto, const Data& hoje);

private:
    RegrasEstoque(); ///< nao instanciavel
};

#endif
