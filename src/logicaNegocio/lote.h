/**
 * @file lote.h
 * @brief Interface LoteEstoque
 */
#ifndef LOTE_H
#define LOTE_H

#include <string>
#include "data.h"

/**
 * @brief Lote de um produto numa unidade
 * @details Cada entrada de mercadoria vira um lote, com validade propria. As
 *          vendas baixam o saldo dos lotes. A implementacao fica em LoteEstoqueImpl.
 */
class LoteEstoque {
public:
    virtual ~LoteEstoque() {} ///< destrutor virtual

    /// @return id do lote
    virtual int id() const = 0;
    /// @return unidade onde o lote esta
    virtual int idUnidade() const = 0;
    /// @return codigo do produto do lote
    virtual const std::string& codigoProduto() const = 0;
    /// @return quantidade recebida
    virtual int quantidadeInicial() const = 0;
    /// @return quantidade que ainda resta
    virtual int saldo() const = 0;
    /// @return data de recebimento
    virtual const Data& dataEntrada() const = 0;
    /// @return validade do lote
    virtual const Data& validade() const = 0;

    /**
     * @brief Diz se o lote ja venceu
     * @param hoje data de referencia
     * @return true se hoje for depois da validade
     */
    virtual bool vencido(const Data& hoje) const = 0;

    /**
     * @brief Desconta uma quantidade do saldo do lote
     * @param quantidade quantidade vendida a retirar (no maximo o saldo)
     */
    virtual void baixar(int quantidade) = 0;
};

#endif
