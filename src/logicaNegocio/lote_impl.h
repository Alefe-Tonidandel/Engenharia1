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
    LoteEstoqueBody(); ///< lote vazio
    /// @copydoc LoteEstoqueImpl::LoteEstoqueImpl(int, int, const std::string&, int, const Data&, const Data&)
    LoteEstoqueBody(int id, int idUnidade, const std::string& codigoProduto, int quantidade,
                    const Data& dataEntrada, const Data& validade);
    /// @copydoc LoteEstoqueImpl::LoteEstoqueImpl(int, int, const std::string&, int, int, const Data&, const Data&)
    LoteEstoqueBody(int id, int idUnidade, const std::string& codigoProduto,
                    int quantidadeInicial, int saldo,
                    const Data& dataEntrada, const Data& validade);
    ~LoteEstoqueBody(); ///< destrutor

    /// @copydoc LoteEstoque::id
    int id() const;
    /// @copydoc LoteEstoque::idUnidade
    int idUnidade() const;
    /// @copydoc LoteEstoque::codigoProduto
    const std::string& codigoProduto() const;
    /// @copydoc LoteEstoque::quantidadeInicial
    int quantidadeInicial() const;
    /// @copydoc LoteEstoque::saldo
    int saldo() const;
    /// @copydoc LoteEstoque::dataEntrada
    const Data& dataEntrada() const;
    /// @copydoc LoteEstoque::validade
    const Data& validade() const;

    /// @copydoc LoteEstoque::vencido
    bool vencido(const Data& hoje) const;
    /// @copydoc LoteEstoque::baixar
    void baixar(int quantidade);

private:
    int         id_;                ///< id do lote
    int         idUnidade_;         ///< unidade
    std::string codigoProduto_;     ///< produto
    int         quantidadeInicial_; ///< quantidade recebida
    int         saldo_;             ///< quantidade restante
    Data        dataEntrada_;       ///< data de recebimento
    Data        validade_;          ///< validade
};

/**
 * @brief Classe concreta LoteEstoque (handle de LoteEstoqueBody)
 * @details Copias compartilham o corpo: baixar() numa copia muda o saldo de todas.
 */
class LOGICA_API LoteEstoqueImpl : public LoteEstoque, public Handle<LoteEstoqueBody> {
    public:
        LoteEstoqueImpl(); ///< lote vazio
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
        /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o lote copiado
     */
        LoteEstoqueImpl(const LoteEstoqueImpl& o);
        /**
         * @brief Atribuicao (compartilha o corpo)
         * @param o lote atribuido
         * @return este objeto
         */
        LoteEstoqueImpl& operator=(const LoteEstoqueImpl& o);
        ~LoteEstoqueImpl(); ///< destrutor

        int id() const override;
        int idUnidade() const override;
        const std::string& codigoProduto() const override;
        int quantidadeInicial() const override;
        int saldo() const override;
        const Data& dataEntrada() const override;
        const Data& validade() const override;
        
        bool vencido(const Data& hoje) const override;
        void baixar(int quantidade) override;
};

#endif
