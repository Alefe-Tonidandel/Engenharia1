/**
 * @file banco_sqlite.h
 * @brief Declaracao de BancoSQLiteBody (corpo) e BancoSQLite (handle): Banco persistente
 */
#ifndef BANCO_SQLITE_H
#define BANCO_SQLITE_H

#include "dados_global.h"
#include "banco.h"
#include "banco_impl.h"
#include "mappers.h"
#include "handle_body.h"

/**
 * @brief Corpo do banco SQLite
 * @details Ao ser criado, carrega todas as linhas pelos Data Mappers para um
 *          BancoImpl, que funciona como identity map: cada linha vira um unico
 *          objeto, e os ponteiros devolvidos continuam validos.
 *          Toda gravacao vai primeiro para o SQLite (pelo mapper) e so depois
 *          para o identity map; se o SQLite recusar, ErroPersistencia e lancada
 *          e a memoria nao muda.
 */
class DADOS_API BancoSQLiteBody : public Body {
public:
    /**
     * @brief Carrega o banco aberto em ConexaoBanco
     * @throw ErroPersistencia se a conexao nao estiver aberta
     */
    BancoSQLiteBody();
    ~BancoSQLiteBody(); ///< destrutor (desfaz uma transacao deixada aberta)

    /// @copydoc Banco::buscarProduto(const std::string&)
    Produto* buscarProduto(const std::string& codigo);
    /// @copydoc Banco::buscarProduto(const std::string&) const
    const Produto* buscarProduto(const std::string& codigo) const;
    /// @copydoc Banco::adicionarProduto
    const Produto& adicionarProduto(const DadosProduto& dados);
    /// @copydoc Banco::atualizarProduto
    void atualizarProduto(const Produto& p);
    /// @copydoc Banco::quantidadeProdutos
    int quantidadeProdutos() const;
    /// @copydoc Banco::produto
    const Produto& produto(int i) const;

    /// @copydoc Banco::adicionarLote
    const LoteEstoque& adicionarLote(int idUnidade, const std::string& codigoProduto,
                                     int quantidade, const Data& dataEntrada,
                                     const Data& validade);
    /// @copydoc Banco::atualizarLote
    void atualizarLote(const LoteEstoque& l);
    /// @copydoc Banco::quantidadeLotes
    int quantidadeLotes() const;
    /// @copydoc Banco::lote(int)
    LoteEstoque& lote(int i);
    /// @copydoc Banco::lote(int) const
    const LoteEstoque& lote(int i) const;
    /// @copydoc Banco::buscarLote
    const LoteEstoque* buscarLote(int id) const;

    /// @copydoc Banco::adicionarVenda
    const Venda& adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                int quantidade, const Dinheiro& valorTotal,
                                const Data& data, int idUsuario);
    /// @copydoc Banco::quantidadeVendas
    int quantidadeVendas() const;
    /// @copydoc Banco::venda
    const Venda& venda(int i) const;

    /// @copydoc Banco::adicionarUsuario
    const Usuario& adicionarUsuario(const DadosUsuario& dados);
    /// @copydoc Banco::buscarUsuario
    const Usuario* buscarUsuario(int id) const;
    /// @copydoc Banco::quantidadeUsuarios
    int quantidadeUsuarios() const;
    /// @copydoc Banco::usuario
    const Usuario& usuario(int i) const;

    /// @copydoc Banco::iniciarTransacao
    void iniciarTransacao();
    /// @copydoc Banco::confirmarTransacao
    void confirmarTransacao();
    /// @copydoc Banco::desfazerTransacao
    void desfazerTransacao();

private:
    void carregar(); ///< (re)le todas as tabelas para o identity map

    BancoImpl     cache_;    ///< identity map: os objetos carregados
    MapperProduto produtos_; ///< mapper da tabela produtos
    MapperLote    lotes_;    ///< mapper da tabela lotes
    MapperVenda   vendas_;   ///< mapper da tabela vendas
    MapperUsuario usuarios_; ///< mapper da tabela usuarios
    bool emTransacao_;       ///< ha uma transacao aberta
};

/**
 * @brief Banco persistente em SQLite (handle de BancoSQLiteBody)
 * @details Implementacao de Banco da familia FabricaSQLite. Usa a conexao do
 *          Singleton ConexaoBanco, que precisa estar aberta antes de criar o
 *          banco. Copias compartilham o mesmo corpo.
 */
class DADOS_API BancoSQLite : public Banco, public Handle<BancoSQLiteBody> {
public:
    BancoSQLite();                                  ///< carrega o banco aberto
    /**
     * @brief Construtor de copia (compartilha o corpo: o mesmo banco)
     * @param o banco copiado
     */
    BancoSQLite(const BancoSQLite& o);
    /**
     * @brief Atribuicao (compartilha o corpo)
     * @param o banco atribuido
     * @return este banco
     */
    BancoSQLite& operator=(const BancoSQLite& o);
    ~BancoSQLite();                                 ///< destrutor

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

    void iniciarTransacao() override;
    void confirmarTransacao() override;
    void desfazerTransacao() override;

private:
    /// @return o corpo, so leitura
    const BancoSQLiteBody& corpo() const { return *pImpl_; }
};

#endif
