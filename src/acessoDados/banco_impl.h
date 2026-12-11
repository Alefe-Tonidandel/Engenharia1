/**
 * @file banco_impl.h
 * @brief Declaracao de BancoBody (corpo) e BancoImpl (handle): Banco em memoria
 */
#ifndef BANCO_IMPL_H
#define BANCO_IMPL_H

#include <string>
#include <vector>
#include "dados_global.h"
#include "banco.h"
#include "produto_impl.h"
#include "lote_impl.h"
#include "venda_impl.h"
#include "usuario_impl.h"
#include "handle_body.h"

/**
 * @brief Corpo do banco em memoria
 * @details Guarda as classes concretas (alocadas com new) em vetores e devolve
 *          as interfaces. O corpo e dono desses objetos e os apaga no destrutor.
 *          Como cada objeto fica sempre no mesmo endereco, as referencias
 *          devolvidas continuam validas quando os vetores crescem.
 */
class DADOS_API BancoBody : public Body {
public:
    BancoBody();  ///< banco vazio
    ~BancoBody(); ///< apaga todos os objetos guardados

    /// @copydoc Banco::buscarProduto(const std::string&)
    Produto* buscarProduto(const std::string& codigo);
    /// @copydoc Banco::buscarProduto(const std::string&) const
    const Produto* buscarProduto(const std::string& codigo) const;
    /// @copydoc Banco::adicionarProduto
    const Produto& adicionarProduto(const DadosProduto& dados);
    /// @copydoc BancoImpl::carregarProduto
    const Produto& carregarProduto(const Produto& p);
    /// @copydoc Banco::quantidadeProdutos
    int quantidadeProdutos() const;
    /// @copydoc Banco::produto
    const Produto& produto(int i) const;

    /// @copydoc Banco::adicionarLote
    const LoteEstoque& adicionarLote(int idUnidade, const std::string& codigoProduto,
                                     int quantidade, const Data& dataEntrada,
                                     const Data& validade);
    /// @copydoc BancoImpl::carregarLote
    const LoteEstoque& carregarLote(const LoteEstoque& l);
    /// @copydoc Banco::quantidadeLotes
    int quantidadeLotes() const;
    /// @copydoc Banco::lote(int)
    LoteEstoque& lote(int i);
    /// @copydoc Banco::lote(int) const
    const LoteEstoque& lote(int i) const;
    /// @copydoc Banco::buscarLote
    const LoteEstoque* buscarLote(int id) const;
    /// @copydoc BancoImpl::proximoIdLote
    int proximoIdLote() const;

    /// @copydoc Banco::adicionarVenda
    const Venda& adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                int quantidade, const Dinheiro& valorTotal,
                                const Data& data, int idUsuario);
    /// @copydoc BancoImpl::carregarVenda
    const Venda& carregarVenda(const Venda& v);
    /// @copydoc Banco::quantidadeVendas
    int quantidadeVendas() const;
    /// @copydoc Banco::venda
    const Venda& venda(int i) const;
    /// @copydoc BancoImpl::proximoIdVenda
    int proximoIdVenda() const;

    /// @copydoc Banco::adicionarUsuario
    const Usuario& adicionarUsuario(const DadosUsuario& dados);
    /// @copydoc Banco::buscarUsuario
    const Usuario* buscarUsuario(int id) const;
    /// @copydoc Banco::quantidadeUsuarios
    int quantidadeUsuarios() const;
    /// @copydoc Banco::usuario
    const Usuario& usuario(int i) const;

private:
    void limpar(); ///< apaga todos os objetos guardados e esvazia os vetores

    std::vector<ProdutoImpl*>     produtos_; ///< catalogo
    std::vector<LoteEstoqueImpl*> lotes_;    ///< lotes
    std::vector<VendaImpl*>       vendas_;   ///< vendas
    std::vector<UsuarioImpl*>     usuarios_; ///< usuarios
    int proximoIdLote_;  ///< id do proximo lote criado
    int proximoIdVenda_; ///< id da proxima venda criada
};

/**
 * @brief Banco em memoria (handle de BancoBody)
 * @details Implementacao de Banco da familia FabricaMemoria: nada e gravado
 *          em disco. Tambem e usado pelo BancoSQLite como identity map (os
 *          objetos carregados do SQLite ficam aqui).
 *
 *          atualizarProduto/atualizarLote nao fazem nada (o objeto alterado ja
 *          e o guardado), e as transacoes nao desfazem alteracoes em memoria.
 *          Copias do BancoImpl compartilham o mesmo banco (o mesmo corpo).
 */
class DADOS_API BancoImpl : public Banco, public Handle<BancoBody> {
public:
    BancoImpl();                                ///< banco vazio
    /**
     * @brief Construtor de copia (compartilha o corpo: o mesmo banco)
     * @param o banco copiado
     */
    BancoImpl(const BancoImpl& o);
    /**
     * @brief Atribuicao (compartilha o corpo)
     * @param o banco atribuido
     * @return este banco
     */
    BancoImpl& operator=(const BancoImpl& o);
    ~BancoImpl();                               ///< destrutor

    Produto* buscarProduto(const std::string& codigo) override;
    const Produto* buscarProduto(const std::string& codigo) const override;
    const Produto& adicionarProduto(const DadosProduto& dados) override;
    void atualizarProduto(const Produto& p) override;
    int quantidadeProdutos() const override;
    const Produto& produto(int i) const override;

    const LoteEstoque& adicionarLote(int idUnidade, const std::string& codigoProduto,
                                     int quantidade, const Data& dataEntrada,
                                     const Data& validade) override;
    void atualizarLote(const LoteEstoque& l) override;
    int quantidadeLotes() const override;
    LoteEstoque& lote(int i) override;
    const LoteEstoque& lote(int i) const override;
    const LoteEstoque* buscarLote(int id) const override;

    const Venda& adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                int quantidade, const Dinheiro& valorTotal,
                                const Data& data, int idUsuario) override;
    int quantidadeVendas() const override;
    const Venda& venda(int i) const override;

    const Usuario& adicionarUsuario(const DadosUsuario& dados) override;
    const Usuario* buscarUsuario(int id) const override;
    int quantidadeUsuarios() const override;
    const Usuario& usuario(int i) const override;

    void iniciarTransacao() override;   ///< nao faz nada (memoria)
    void confirmarTransacao() override; ///< nao faz nada (memoria)
    void desfazerTransacao() override;  ///< nao faz nada (memoria)

    // ---- carga de objetos que ja existem (fora da interface Banco) ----
    /**
     * @brief Guarda uma copia de um produto ja existente, com o preco
     * @details O banco guarda um produto com corpo proprio: alterar depois o
     *          objeto recebido nao muda o catalogo.
     * @param p produto lido do armazenamento
     * @return o produto guardado
     */
    const Produto& carregarProduto(const Produto& p);
    /**
     * @brief Guarda um lote ja existente mantendo id e saldo (ajusta o proximo id)
     * @param l lote lido do armazenamento
     * @return o lote guardado
     */
    const LoteEstoque& carregarLote(const LoteEstoque& l);
    /**
     * @brief Guarda uma venda ja existente mantendo o id (ajusta o proximo id)
     * @param v venda lida do armazenamento
     * @return a venda guardada
     */
    const Venda& carregarVenda(const Venda& v);
    /// @return id que o proximo lote criado vai receber
    int proximoIdLote() const;
    /// @return id que a proxima venda criada vai receber
    int proximoIdVenda() const;

private:
    /// @return o corpo, so leitura
    const BancoBody& corpo() const { return *pImpl_; }
};

#endif
