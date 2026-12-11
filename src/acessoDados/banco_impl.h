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

    Produto* buscarProduto(const std::string& codigo);
    const Produto* buscarProduto(const std::string& codigo) const;
    const Produto& adicionarProduto(const DadosProduto& dados);
    const Produto& carregarProduto(const Produto& p);
    int quantidadeProdutos() const;
    const Produto& produto(int i) const;

    const LoteEstoque& adicionarLote(int idUnidade, const std::string& codigoProduto,
                                     int quantidade, const Data& dataEntrada,
                                     const Data& validade);
    const LoteEstoque& carregarLote(const LoteEstoque& l);
    int quantidadeLotes() const;
    LoteEstoque& lote(int i);
    const LoteEstoque& lote(int i) const;
    const LoteEstoque* buscarLote(int id) const;
    int proximoIdLote() const;

    const Venda& adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                int quantidade, const Dinheiro& valorTotal,
                                const Data& data, int idUsuario);
    const Venda& carregarVenda(const Venda& v);
    int quantidadeVendas() const;
    const Venda& venda(int i) const;
    int proximoIdVenda() const;

    const Usuario& adicionarUsuario(const DadosUsuario& dados, const std::string& hashSenha);
    const Usuario* buscarUsuarioPorLogin(const std::string& login) const;
    std::string hashSenha(int idUsuario) const;
    int quantidadeUsuarios() const;

private:
    /// usuario guardado junto com as credenciais
    struct RegistroUsuario {
        UsuarioImpl* usuario;   ///< usuario (o corpo e dono)
        std::string  login;     ///< login
        std::string  hashSenha; ///< hash da senha
    };

    void limpar(); ///< apaga todos os objetos guardados e esvazia os vetores

    std::vector<ProdutoImpl*>     produtos_; ///< catalogo
    std::vector<LoteEstoqueImpl*> lotes_;    ///< lotes
    std::vector<VendaImpl*>       vendas_;   ///< vendas
    std::vector<RegistroUsuario>  usuarios_; ///< usuarios e credenciais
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
    BancoImpl(const BancoImpl& o);              ///< compartilha o corpo
    BancoImpl& operator=(const BancoImpl& o);   ///< compartilha o corpo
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

    const Usuario& adicionarUsuario(const DadosUsuario& dados,
                                    const std::string& hashSenha) override;
    const Usuario* buscarUsuarioPorLogin(const std::string& login) const override;
    std::string hashSenha(int idUsuario) const override;
    int quantidadeUsuarios() const override;

    void iniciarTransacao() override;   ///< nao faz nada (memoria)
    void confirmarTransacao() override; ///< nao faz nada (memoria)
    void desfazerTransacao() override;  ///< nao faz nada (memoria)

    // ---- carga de objetos que ja existem (fora da interface Banco) ----
    /**
     * @brief Guarda uma copia de um produto ja existente, com o preco
     * @details O banco guarda um produto com corpo proprio: alterar depois o
     *          objeto recebido nao muda o catalogo.
     */
    const Produto& carregarProduto(const Produto& p);
    /// Guarda um lote ja existente mantendo id e saldo (ajusta o proximo id)
    const LoteEstoque& carregarLote(const LoteEstoque& l);
    /// Guarda uma venda ja existente mantendo o id (ajusta o proximo id)
    const Venda& carregarVenda(const Venda& v);
    int proximoIdLote() const;  ///< id que o proximo lote criado vai receber
    int proximoIdVenda() const; ///< id que a proxima venda criada vai receber

private:
    const BancoBody& corpo() const { return *pImpl_; } ///< acesso const ao corpo
};

#endif
