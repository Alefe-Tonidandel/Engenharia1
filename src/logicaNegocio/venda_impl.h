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
    VendaBody();
    VendaBody(int id, int idUnidade, const std::string& codigoProduto,
              int quantidade, const Dinheiro& valorTotal, const Data& data,
              int idUsuario);
    ~VendaBody();

    int id() const;
    int idUnidade() const;
    const std::string& codigoProduto() const;
    int quantidade() const;
    const Dinheiro& valorTotal() const;
    const Data& data() const;
    int idUsuario() const;

private:
    int         id_, idUnidade_;
    std::string codigoProduto_;
    int         quantidade_;
    Dinheiro    valorTotal_;
    Data        data_;
    int         idUsuario_;
};

/**
 * @brief Implementação concreta de venda (handle de VendaBody)
 * 
 */
class LOGICA_API VendaImpl : public Venda, public Handle<VendaBody> {
    public:
        VendaImpl();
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
        VendaImpl(const VendaImpl& o);
        VendaImpl& operator=(const VendaImpl& o);
        ~VendaImpl();

        int id() const override;
        int idUnidade() const override;
        const std::string& codigoProduto() const override;
        int quantidade() const override;
        const Dinheiro& valorTotal() const override;
        const Data& data() const override;
        int idUsuario() const override;
};

#endif
