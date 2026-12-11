/**
 * @file lote_impl.h
 * @brief Declaracao de LoteEstoqueBody (corpo) e LoteEstoqueImpl (handle), implementacao de LoteEstoque
 * 
 */
#ifndef LOTE_IMPL_H
#define LOTE_IMPL_H

#include <string>
#include "lote.h"
#include "handle_body.h"

/**
 * @brief Corpo do lote: guarda os dados e o saldo
 */
class LOGICA_API LoteEstoqueBody : public Body {
public:
    LoteEstoqueBody();
    LoteEstoqueBody(int id, int idUnidade, const std::string& codigoProduto, int quantidade,
                    const Data& dataEntrada, const Data& validade);
    LoteEstoqueBody(int id, int idUnidade, const std::string& codigoProduto,
                    int quantidadeInicial, int saldo,
                    const Data& dataEntrada, const Data& validade);
    ~LoteEstoqueBody();

    int id() const;
    int idUnidade() const;
    const std::string& codigoProduto() const;
    int quantidadeInicial() const;
    int saldo() const;
    const Data& dataEntrada() const;
    const Data& validade() const;

    bool vencido(const Data& hoje) const;
    void baixar(int quantidade);

private:
    int         id_, idUnidade_;
    std::string codigoProduto_;
    int         quantidadeInicial_, saldo_;
    Data        dataEntrada_, validade_;
};

/**
 * @brief Classe concreta LoteEstoque (handle de LoteEstoqueBody)
 * @details Copias compartilham o corpo: baixar() numa copia muda o saldo de todas.
 */
class LOGICA_API LoteEstoqueImpl : public LoteEstoque, public Handle<LoteEstoqueBody> {
    public:
        LoteEstoqueImpl();
        /**
         * @brief Cria um lote
         * 
         * @param id Identificação do lote
         * @param idUnidade Unidade que estamos dando entrada 
         * @param codigoProduto Codigo de identificação do produto
         * @param quantidade Quantidade que esta chegando
         * @param dataEntrada Data de recebimento
         * @param validade Validade do lote 
         */
        LoteEstoqueImpl(int id, int idUnidade, const std::string& codigoProduto, int quantidade, const Data& dataEntrada, const Data& validade);
        /**
         * @brief Recria um lote ja existente, com o saldo que ele tinha
         * @details Usado pela camada de acesso a dados ao carregar os lotes.
         * @param id                Identificacao do lote
         * @param idUnidade         Unidade do lote
         * @param codigoProduto     Codigo do produto
         * @param quantidadeInicial Quantidade que chegou
         * @param saldo             Quantidade que ainda resta
         * @param dataEntrada       Data de recebimento
         * @param validade          Validade do lote
         */
        LoteEstoqueImpl(int id, int idUnidade, const std::string& codigoProduto,
                        int quantidadeInicial, int saldo,
                        const Data& dataEntrada, const Data& validade);
        LoteEstoqueImpl(const LoteEstoqueImpl& o);
        LoteEstoqueImpl& operator=(const LoteEstoqueImpl& o);
        ~LoteEstoqueImpl();

        int id() const override;
        int idUnidade() const override;
        const std::string& codigoProduto() const override;
        int quantidadeInicial() const override;
        int saldo() const override;
        const Data& dataEntrada() const override;
        const Data& validade() const override;
        
        bool vencido(const Data& hoje) const override;   // vale ate o dia da validade
        void baixar(int quantidade) override;            // desconta do saldo
};

#endif
