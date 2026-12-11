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

    Produto* buscarProduto(const std::string& codigo);
    const Produto* buscarProduto(const std::string& codigo) const;
    const Produto& adicionarProduto(const DadosProduto& dados);
    void atualizarProduto(const Produto& p);
    int quantidadeProdutos() const;
    const Produto& produto(int i) const;

    const LoteEstoque& adicionarLote(int idUnidade, const std::string& codigoProduto,
                                     int quantidade, const Data& dataEntrada,
                                     const Data& validade);
    void atualizarLote(const LoteEstoque& l);
    int quantidadeLotes() const;
    LoteEstoque& lote(int i);
    const LoteEstoque& lote(int i) const;
    const LoteEstoque* buscarLote(int id) const;

    const Venda& adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                int quantidade, const Dinheiro& valorTotal,
                                const Data& data, int idUsuario);
    int quantidadeVendas() const;
    const Venda& venda(int i) const;

    const Usuario& adicionarUsuario(const DadosUsuario& dados, const std::string& hashSenha);
    const Usuario* buscarUsuarioPorLogin(const std::string& login) const;
    std::string hashSenha(int idUsuario) const;
    int quantidadeUsuarios() const;

    void iniciarTransacao();
    void confirmarTransacao();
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
    BancoSQLite(const BancoSQLite& o);              ///< compartilha o corpo
    BancoSQLite& operator=(const BancoSQLite& o);   ///< compartilha o corpo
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

    const Usuario& adicionarUsuario(const DadosUsuario& dados,
                                    const std::string& hashSenha) override;
    const Usuario* buscarUsuarioPorLogin(const std::string& login) const override;
    std::string hashSenha(int idUsuario) const override;
    int quantidadeUsuarios() const override;

    void iniciarTransacao() override;
    void confirmarTransacao() override;
    void desfazerTransacao() override;

private:
    const BancoSQLiteBody& corpo() const { return *pImpl_; } ///< acesso const ao corpo
};

#endif
