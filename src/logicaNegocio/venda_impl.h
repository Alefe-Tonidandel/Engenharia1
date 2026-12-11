/**
 * @file venda_impl.h
 * @brief Declaracao de VendaBody (corpo) e VendaImpl (handle), implementacao de Venda
 * 
 */
#ifndef VENDA_IMPL_H
#define VENDA_IMPL_H

#include "venda.h"
#include "handle_body.h"
#include <string>

/**
 * @brief Corpo da venda: guarda os dados do registro
 */
class LOGICA_API VendaBody : public Body {
public:
    VendaBody(); ///< venda vazia
    /// @copydoc VendaImpl::VendaImpl(int, int, const std::string&, int, const Dinheiro&, const Data&, int)
    VendaBody(int id, int idUnidade, const std::string& codigoProduto,
              int quantidade, const Dinheiro& valorTotal, const Data& data,
              int idUsuario);
    ~VendaBody(); ///< destrutor

    /// @copydoc Venda::id
    int id() const;
    /// @copydoc Venda::idUnidade
    int idUnidade() const;
    /// @copydoc Venda::codigoProduto
    const std::string& codigoProduto() const;
    /// @copydoc Venda::quantidade
    int quantidade() const;
    /// @copydoc Venda::valorTotal
    const Dinheiro& valorTotal() const;
    /// @copydoc Venda::data
    const Data& data() const;
    /// @copydoc Venda::idUsuario
    int idUsuario() const;

private:
    int         id_;            ///< id da venda
    int         idUnidade_;     ///< unidade
    std::string codigoProduto_; ///< produto vendido
    int         quantidade_;    ///< quantidade vendida
    Dinheiro    valorTotal_;    ///< preco x quantidade
    Data        data_;          ///< dia da venda
    int         idUsuario_;     ///< quem vendeu
};

/**
 * @brief Implementacao concreta de venda (handle de VendaBody)
 */
class LOGICA_API VendaImpl : public Venda, public Handle<VendaBody> {
    public:
        VendaImpl(); ///< venda vazia
        /**
         * @brief Cria o registro de uma venda
         * 
         * @param id Identificador da venda 
         * @param idUnidade Unidade
         * @param codigoProduto Codigo do produto
         * @param quantidade Quantidade vendida
         * @param valorTotal Valor total da venda
         * @param data Dia da venda
         * @param idUsuario Quem realizou a venda
         */
        VendaImpl(int id, int idUnidade, const std::string& codigoProduto,
            int quantidade, const Dinheiro& valorTotal, const Data& data,
            int idUsuario);
        /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o venda copiado
     */
        VendaImpl(const VendaImpl& o);
        /**
         * @brief Atribuicao (compartilha o corpo)
         * @param o venda atribuido
         * @return este objeto
         */
        VendaImpl& operator=(const VendaImpl& o);
        ~VendaImpl(); ///< destrutor

        int id() const override;
        int idUnidade() const override;
        const std::string& codigoProduto() const override;
        int quantidade() const override;
        const Dinheiro& valorTotal() const override;
        const Data& data() const override;
        int idUsuario() const override;
};

#endif
