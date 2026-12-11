/**
 * @file produto.h
 * @brief Interface Produto e struct DadosProduto
 */
#ifndef PRODUTO_H
#define PRODUTO_H

#include <string>
#include "dinheiro.h"

/**
 * @brief Dados para cadastrar um produto
 */
struct DadosProduto {
    std::string codigo;        ///< codigo unico na rede (ex.: BP-1265)
    std::string nome;          ///< nome mostrado nas telas
    std::string categoria;     ///< categoria; "/" separa subcategorias (ex.: Mercearia/Graos)
    Dinheiro    custo;         ///< custo de compra
    int         estoqueMinimo; ///< quantidade abaixo da qual o produto e sinalizado
};

/**
 * @brief Produto do catalogo da rede
 * @details Cadastrado sem preco; o preco padrao e definido depois e nao pode
 *          ficar abaixo do custo. A implementacao fica em ProdutoImpl.
 */
class Produto {
public:
    virtual ~Produto() {} ///< destrutor virtual

    /// @return codigo unico do produto
    virtual const std::string& codigo() const = 0;
    /// @return nome do produto
    virtual const std::string& nome() const = 0;
    /// @return categoria, com subcategorias separadas por "/"
    virtual const std::string& categoria() const = 0;
    /// @return custo de compra
    virtual const Dinheiro& custo() const = 0;
    /// @return preco padrao de venda (so tem sentido se temPreco())
    virtual const Dinheiro& preco() const = 0;
    /// @return estoque minimo desejado por unidade
    virtual int estoqueMinimo() const = 0;

    /// @return true se o preco padrao ja foi definido
    virtual bool temPreco() const = 0;
    /**
     * @brief Define o preco padrao de venda
     * @param preco novo preco (a validacao contra o custo fica no ServicoCadastros)
     */
    virtual void setPreco(const Dinheiro& preco) = 0;
};

#endif
