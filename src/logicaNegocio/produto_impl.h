/**
 * @file produto_impl.h
 * @brief Declaracao de ProdutoBody (corpo) e ProdutoImpl (handle), implementacao da interface Produto
 * 
 */

#ifndef PRODUTO_IMPL_H
#define PRODUTO_IMPL_H

#include <string>
#include "produto.h"
#include "handle_body.h"

/**
 * @brief Corpo do produto: guarda os dados e a regra de preco
 */
class LOGICA_API ProdutoBody : public Body {
public:
    ProdutoBody(); ///< produto vazio
    /// @copydoc ProdutoImpl::ProdutoImpl(const std::string&, const std::string&, const std::string&, const Dinheiro&, int)
    ProdutoBody(const std::string& codigo, const std::string& nome,
                const std::string& categoria, const Dinheiro& custo, int estoqueMinimo);
    ~ProdutoBody(); ///< destrutor

    /// @copydoc Produto::codigo
    const std::string& codigo() const;
    /// @copydoc Produto::nome
    const std::string& nome() const;
    /// @copydoc Produto::categoria
    const std::string& categoria() const;
    /// @copydoc Produto::custo
    const Dinheiro& custo() const;
    /// @copydoc Produto::preco
    const Dinheiro& preco() const;
    /// @copydoc Produto::estoqueMinimo
    int estoqueMinimo() const;

    /// @copydoc Produto::temPreco
    bool temPreco() const;
    /// @copydoc Produto::setPreco
    void setPreco(const Dinheiro& preco);

private:
    std::string codigo_;        ///< codigo unico
    std::string nome_;          ///< nome
    std::string categoria_;     ///< categoria (com subcategorias)
    Dinheiro    custo_;         ///< custo de compra
    Dinheiro    preco_;         ///< preco padrao (valido se temPreco())
    int         estoqueMinimo_; ///< estoque minimo
};

/**
 * @brief Classe concreta de produto (handle de ProdutoBody)
 * @details Copias compartilham o corpo: um setPreco feito numa copia
 *          aparece em todas.
 */
class LOGICA_API ProdutoImpl : public Produto, public Handle<ProdutoBody> {
    public:
        ProdutoImpl(); ///<prod vazio
        /**
         * @brief Cria um produto sem preco de venda
         * 
         * @param codigo Identificação do produto
         * @param nome Nome do produto que queremos cadastrar
         * @param categoria De qual area o produto é
         * @param custo Custo de compra do produto
         * @param estoqueMinimo Valor minimo que temos que manter o produto em estoque
         */
        ProdutoImpl(const std::string& codigo, const std::string& nome, const std::string& categoria, const Dinheiro& custo, int estoqueMinimo);
        /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o produto copiado
     */
        ProdutoImpl(const ProdutoImpl& o);
        /**
         * @brief Atribuicao (compartilha o corpo)
         * @param o produto atribuido
         * @return este objeto
         */
        ProdutoImpl& operator=(const ProdutoImpl& o);
        ~ProdutoImpl(); ///< destrutor

        const std::string& codigo() const override;
        const std::string& nome() const override;
        const std::string& categoria() const override;
        const Dinheiro& custo() const override;
        const Dinheiro& preco() const override;
        int estoqueMinimo() const override;

        bool temPreco() const override;
        void setPreco(const Dinheiro& preco) override;
};

#endif
