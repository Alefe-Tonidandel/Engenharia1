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
    /// Todos os produtos, na ordem em que foram cadastrados
    std::vector<ProdutoImpl> carregarTodos() const;
    /// INSERT de um produto novo (preco 0 = sem preco)
    void inserir(const Produto& p) const;
    /// UPDATE do preco do produto
    void atualizar(const Produto& p) const;
};

/**
 * @brief Mapper da tabela lotes
 */
class DADOS_API MapperLote {
public:
    /// Todos os lotes, em ordem de id
    std::vector<LoteEstoqueImpl> carregarTodos() const;
    /// INSERT de um lote novo, com o id escolhido pelo Banco
    void inserir(const LoteEstoque& l) const;
    /// UPDATE do saldo do lote
    void atualizar(const LoteEstoque& l) const;
};

/**
 * @brief Mapper da tabela vendas
 */
class DADOS_API MapperVenda {
public:
    /// Todas as vendas, em ordem de id
    std::vector<VendaImpl> carregarTodos() const;
    /// INSERT de uma venda nova, com o id escolhido pelo Banco
    void inserir(const Venda& v) const;
};

/**
 * @brief Mapper da tabela usuarios
 */
class DADOS_API MapperUsuario {
public:
    /// Linha da tabela usuarios: o usuario e as credenciais
    struct Registro {
        UsuarioImpl usuario;   ///< dados do usuario
        std::string login;     ///< login
        std::string hashSenha; ///< hash da senha
    };
    /// Todos os usuarios, em ordem de id
    std::vector<Registro> carregarTodos() const;
    /// INSERT de um usuario com login e hash da senha
    void inserir(const DadosUsuario& dados, const std::string& hashSenha) const;
};

#endif
