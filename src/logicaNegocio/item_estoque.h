/**
 * @file item_estoque.h
 * @brief Declaracao das classes ItemEstoque (handle) e ItemEstoqueBody (corpo),
 *        linhas do resultado da consulta de estoque
 */
#ifndef ITEM_ESTOQUE_H
#define ITEM_ESTOQUE_H

#include <string>
#include "data.h"
#include "handle_body.h"

/**
 * @brief Corpo de ItemEstoque: guarda os dados da linha da consulta
 */
class LOGICA_API ItemEstoqueBody : public Body {
public:
    ItemEstoqueBody(); ///< item vazio
    /// @copydoc ItemEstoque::ItemEstoque(const std::string&, const std::string&, int, int, int, bool, const Data&)
    ItemEstoqueBody(const std::string& codigoProduto, const std::string& nome,
                    int quantidade, int quantidadeVencida, int estoqueMinimo,
                    bool temValidade, const Data& validadeMaisProxima);
    ~ItemEstoqueBody(); ///< destrutor

    /// @return codigo do produto
    const std::string& codigoProduto() const;
    /// @return nome do produto
    const std::string& nome() const;
    /// @return soma dos saldos dos lotes validos
    int quantidade() const;
    /// @return soma dos saldos dos lotes vencidos
    int quantidadeVencida() const;
    /// @return estoque minimo do produto
    int estoqueMinimo() const;
    /// @return true se existe pelo menos um lote valido
    bool temValidade() const;
    /// @return validade do lote valido que vence primeiro (se temValidade())
    const Data& validadeMaisProxima() const;
    /// @return true se a quantidade valida esta abaixo do estoque minimo
    bool abaixoDoMinimo() const;

private:
    std::string codigoProduto_;       ///< codigo do produto
    std::string nome_;                ///< nome do produto
    int quantidade_;                  ///< saldo valido
    int quantidadeVencida_;           ///< saldo vencido
    int estoqueMinimo_;               ///< estoque minimo
    bool temValidade_;                ///< existe lote valido
    Data validadeMaisProxima_;        ///< validade que vence primeiro
};

/**
 * @brief Situacao do estoque de um produto numa unidade (handle de ItemEstoqueBody)
 */
class LOGICA_API ItemEstoque : public Handle<ItemEstoqueBody> {
public:
    ItemEstoque(); ///< item vazio
    /**
     * @brief Cria um item da consulta de estoque 
     * 
     * @param codigoProduto Codigo do produto
     * @param nome Nome do produto
     * @param quantidade soma dos saldos dos lotes ainda validos
     * @param quantidadeVencida Soma dos lotes ja vencidos
     * @param estoqueMinimo qtd minima desejada em estoque
     * @param temValidade true se existe pelo menos um lote valido
     * @param validadeMaisProxima validade do lote valido que vence primeiro
     */
    ItemEstoque(const std::string& codigoProduto, const std::string& nome,
                int quantidade, int quantidadeVencida, int estoqueMinimo,
                bool temValidade, const Data& validadeMaisProxima);
    /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o item copiado
     */
    ItemEstoque(const ItemEstoque& o);
    /**
     * @brief Atribuicao (compartilha o corpo)
     * @param o item atribuido
     * @return este item
     */
    ItemEstoque& operator=(const ItemEstoque& o);
    ~ItemEstoque(); ///< destrutor

    /// @return codigo do produto
    const std::string& codigoProduto() const;
    /// @return nome do produto
    const std::string& nome() const;
    /// @return soma dos saldos dos lotes validos
    int quantidade() const;
    /// @return soma dos saldos dos lotes vencidos
    int quantidadeVencida() const;
    /// @return estoque minimo do produto
    int estoqueMinimo() const;
    /// @return true se existe pelo menos um lote valido
    bool temValidade() const;
    /// @return validade do lote valido que vence primeiro (se temValidade())
    const Data& validadeMaisProxima() const;
    /// @return true se a quantidade valida esta abaixo do estoque minimo
    bool abaixoDoMinimo() const;
};

#endif
