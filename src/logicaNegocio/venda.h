/**
 * @file venda.h
 * @brief Interface Venda
 */
#ifndef VENDA_H
#define VENDA_H

#include <string>
#include "data.h"
#include "dinheiro.h"

/**
 * @brief Registro de uma venda
 * @details Criado pelo ServicoEstoque depois de baixar os lotes. A
 *          implementacao fica em VendaImpl.
 */
class Venda {
public:
    virtual ~Venda() {} ///< destrutor virtual

    /// @return id da venda
    virtual int id() const = 0;
    /// @return unidade onde a venda foi feita
    virtual int idUnidade() const = 0;
    /// @return codigo do produto vendido
    virtual const std::string& codigoProduto() const = 0;
    /// @return quantidade vendida
    virtual int quantidade() const = 0;
    /// @return preco padrao x quantidade
    virtual const Dinheiro& valorTotal() const = 0;
    /// @return dia da venda
    virtual const Data& data() const = 0;
    /// @return id do usuario que vendeu
    virtual int idUsuario() const = 0;
};

#endif
