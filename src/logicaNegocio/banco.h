/**
 * @file banco.h
 * @brief Interface Banco: repositorio de produtos, lotes, vendas e usuarios
 */
#ifndef BANCO_H
#define BANCO_H

#include <string>
#include "produto.h"
#include "lote.h"
#include "venda.h"
#include "usuario.h"
#include "erro_persistencia.h"

/**
 * @brief Repositorio do sistema (porta da camada de acesso a dados)
 * @details Definida na logica e implementada na camada de acesso a dados
 *          (BancoImpl em memoria, BancoSQLite em SQLite). Os servicos so
 *          conhecem esta interface, recebida por injecao.
 *
 *          Os objetos devolvidos pertencem ao banco e continuam validos
 *          enquanto o banco existir (identity map). Quem altera um objeto
 *          devolvido (setPreco, baixar) deve chamar atualizarProduto /
 *          atualizarLote para a mudanca ser gravada.
 *
 *          Os metodos que gravam podem lancar ErroPersistencia.
 */
class Banco {
public:
    virtual ~Banco() {} ///< destrutor virtual

    // ---------------- produtos ----------------
    /**
     * @brief Busca um produto pelo codigo, para alteracao
     * @param codigo codigo do produto (ex.: BP-1265)
     * @return o produto, ou nullptr se nao existir
     */
    virtual Produto* buscarProduto(const std::string& codigo) = 0;
    /**
     * @brief Busca um produto pelo codigo, so leitura
     * @param codigo codigo do produto
     * @return o produto, ou nullptr se nao existir
     */
    virtual const Produto* buscarProduto(const std::string& codigo) const = 0;
    /**
     * @brief Cria e guarda um produto novo, ainda sem preco
     * @param dados codigo, nome, categoria, custo e estoque minimo
     * @return o produto guardado
     */
    virtual const Produto& adicionarProduto(const DadosProduto& dados) = 0;
    /**
     * @brief Grava as alteracoes feitas num produto devolvido pelo banco
     * @param p produto alterado (por exemplo com setPreco)
     */
    virtual void atualizarProduto(const Produto& p) = 0;
    /// @return numero de produtos do catalogo
    virtual int quantidadeProdutos() const = 0;
    /**
     * @brief Produto pela posicao, na ordem de cadastro
     * @param i posicao (0 <= i < quantidadeProdutos())
     * @return o i-esimo produto
     */
    virtual const Produto& produto(int i) const = 0;

    // ---------------- lotes ----------------
    /**
     * @brief Cria e guarda um lote novo (o banco escolhe o id)
     * @param idUnidade     unidade que recebeu o lote
     * @param codigoProduto produto do lote
     * @param quantidade    quantidade recebida (vira o saldo inicial)
     * @param dataEntrada   data de recebimento
     * @param validade      validade do lote
     * @return o lote guardado
     */
    virtual const LoteEstoque& adicionarLote(int idUnidade, const std::string& codigoProduto,
                                             int quantidade, const Data& dataEntrada,
                                             const Data& validade) = 0;
    /**
     * @brief Grava as alteracoes (saldo) feitas num lote devolvido pelo banco
     * @param l lote alterado (por exemplo com baixar)
     */
    virtual void atualizarLote(const LoteEstoque& l) = 0;
    /// @return numero de lotes guardados
    virtual int quantidadeLotes() const = 0;
    /**
     * @brief Lote pela posicao, para alteracao (depois chame atualizarLote)
     * @param i posicao (0 <= i < quantidadeLotes())
     * @return o i-esimo lote
     */
    virtual LoteEstoque& lote(int i) = 0;
    /**
     * @brief Lote pela posicao, so leitura
     * @param i posicao (0 <= i < quantidadeLotes())
     * @return o i-esimo lote
     */
    virtual const LoteEstoque& lote(int i) const = 0;
    /**
     * @brief Busca um lote pelo id
     * @param id id do lote
     * @return o lote, ou nullptr se nao existir
     */
    virtual const LoteEstoque* buscarLote(int id) const = 0;

    // ---------------- vendas ----------------
    /**
     * @brief Cria e guarda o registro de uma venda (o banco escolhe o id)
     * @param idUnidade     unidade da venda
     * @param codigoProduto produto vendido
     * @param quantidade    quantidade vendida
     * @param valorTotal    preco x quantidade
     * @param data          dia da venda
     * @param idUsuario     quem vendeu
     * @return a venda guardada
     */
    virtual const Venda& adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                        int quantidade, const Dinheiro& valorTotal,
                                        const Data& data, int idUsuario) = 0;
    /// @return numero de vendas registradas
    virtual int quantidadeVendas() const = 0;
    /**
     * @brief Venda pela posicao, na ordem de registro
     * @param i posicao (0 <= i < quantidadeVendas())
     * @return a i-esima venda
     */
    virtual const Venda& venda(int i) const = 0;

    // ---------------- usuarios ----------------
    /**
     * @brief Guarda um usuario
     * @param dados id, nome, perfil e unidade
     * @return o usuario guardado
     * @throw ErroPersistencia se o id ja existir
     */
    virtual const Usuario& adicionarUsuario(const DadosUsuario& dados) = 0;
    /**
     * @brief Busca um usuario pelo id
     * @param id id do usuario
     * @return o usuario, ou nullptr se nao existir
     */
    virtual const Usuario* buscarUsuario(int id) const = 0;
    /// @return numero de usuarios cadastrados
    virtual int quantidadeUsuarios() const = 0;
    /**
     * @brief Usuario pela posicao, na ordem de cadastro
     * @param i posicao (0 <= i < quantidadeUsuarios())
     * @return o i-esimo usuario
     */
    virtual const Usuario& usuario(int i) const = 0;

    // ---------------- transacao ----------------
    /// Inicia uma transacao: as gravacoes seguintes so valem apos confirmar
    virtual void iniciarTransacao() = 0;
    /// Confirma as gravacoes feitas desde iniciarTransacao
    virtual void confirmarTransacao() = 0;
    /**
     * @brief Desfaz as gravacoes feitas desde iniciarTransacao
     * @details Recarrega os objetos do armazenamento: referencias obtidas antes
     *          podem deixar de ser validas.
     */
    virtual void desfazerTransacao() = 0;
};

#endif
