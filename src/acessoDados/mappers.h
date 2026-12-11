/**
 * @file mappers.h
 * @brief Data Mappers: traduzem entre os objetos da logica e as tabelas do SQLite
 * @details Padrao Data Mapper: as entidades (ProdutoImpl, LoteEstoqueImpl,
 *          VendaImpl, UsuarioImpl) nao sabem nada de SQL; cada mapper conhece
 *          uma tabela e faz a ida (inserir/atualizar) e a volta (carregarTodos).
 *          Usam a conexao do Singleton ConexaoBanco e lancam ErroPersistencia
 *          quando o SQLite recusa uma operacao.
 *
 *          Os mappers nao guardam estado, por isso nao usam Handle/Body.
 */
#ifndef MAPPERS_H
#define MAPPERS_H

#include <string>
#include <vector>
#include "dados_global.h"
#include "produto_impl.h"
#include "lote_impl.h"
#include "venda_impl.h"
#include "usuario_impl.h"

/**
 * @brief Mapper da tabela produtos
 */
class DADOS_API MapperProduto {
public:
    /// @return todos os produtos, na ordem em que foram cadastrados
    std::vector<ProdutoImpl> carregarTodos() const;
    /**
     * @brief INSERT de um produto novo (preco 0 = sem preco)
     * @param p produto a gravar
     */
    void inserir(const Produto& p) const;
    /**
     * @brief UPDATE do preco do produto
     * @param p produto alterado
     */
    void atualizar(const Produto& p) const;
};

/**
 * @brief Mapper da tabela lotes
 */
class DADOS_API MapperLote {
public:
    /// @return todos os lotes, em ordem de id
    std::vector<LoteEstoqueImpl> carregarTodos() const;
    /**
     * @brief INSERT de um lote novo, com o id escolhido pelo Banco
     * @param l lote a gravar
     */
    void inserir(const LoteEstoque& l) const;
    /**
     * @brief UPDATE do saldo do lote
     * @param l lote alterado
     */
    void atualizar(const LoteEstoque& l) const;
};

/**
 * @brief Mapper da tabela vendas
 */
class DADOS_API MapperVenda {
public:
    /// @return todas as vendas, em ordem de id
    std::vector<VendaImpl> carregarTodos() const;
    /**
     * @brief INSERT de uma venda nova, com o id escolhido pelo Banco
     * @param v venda a gravar
     */
    void inserir(const Venda& v) const;
};

/**
 * @brief Mapper da tabela usuarios
 */
class DADOS_API MapperUsuario {
public:
    /// @return todos os usuarios, em ordem de id
    std::vector<UsuarioImpl> carregarTodos() const;
    /**
     * @brief INSERT de um usuario
     * @param dados id, nome, perfil e unidade
     */
    void inserir(const DadosUsuario& dados) const;
};

#endif
