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
    ProdutoBody();
    ProdutoBody(const std::string& codigo, const std::string& nome,
                const std::string& categoria, const Dinheiro& custo, int estoqueMinimo);
    ~ProdutoBody();

    const std::string& codigo() const;
    const std::string& nome() const;
    const std::string& categoria() const;
    const Dinheiro& custo() const;
    const Dinheiro& preco() const;
    int estoqueMinimo() const;

    bool temPreco() const;
    void setPreco(const Dinheiro& preco);

private:
    std::string codigo_, nome_, categoria_;
    Dinheiro    custo_, preco_;
    int         estoqueMinimo_;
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
        ProdutoImpl(const ProdutoImpl& o);
        ProdutoImpl& operator=(const ProdutoImpl& o);
        ~ProdutoImpl();

        const std::string& codigo() const override;
        const std::string& nome() const override;
        const std::string& categoria() const override;
        const Dinheiro& custo() const override;
        const Dinheiro& preco() const override;
        int estoqueMinimo() const override;

        bool temPreco() const override;                 // produto recem-cadastrado nao tem
        void setPreco(const Dinheiro& preco) override;
};

#endif
