/**
 * @file fabrica_sqlite.h
 * @brief Familia SQLite da Abstract Factory: FabricaSQLite
 */
#ifndef FABRICA_SQLITE_H
#define FABRICA_SQLITE_H

#include <string>
#include "aplicacao_global.h"
#include "fabrica.h"

/**
 * @brief Fabrica concreta da familia SQLite (dados persistentes)
 * @details Abre o banco de dados ao ser criada e o fecha quando a ultima
 *          FabricaSQLite (contando as copias) deixa de existir. So conhece
 *          INTERFACES: os objetos vem dos Factory Methods de cada modulo
 *          (novoBancoSQLite, novoUsuario, novaSessao, novoServicoCadastros,
 *          novoServicoEstoque).
 */
class APLICACAO_API FabricaSQLite : public Fabrica {
public:
    /**
     * @brief Abre (ou cria) o banco de dados
     * @param caminho arquivo .db (":memory:" = banco so na memoria, usado nos testes)
     * @throw ErroPersistencia se o arquivo nao puder ser aberto
     */
    explicit FabricaSQLite(const std::string& caminho);
    /**
     * @brief Construtor de copia: usa o mesmo banco de dados (ja aberto)
     * @param o fabrica copiada
     */
    FabricaSQLite(const FabricaSQLite& o);
    /**
     * @brief Atribuicao: passa a usar o mesmo arquivo (nada e aberto ou fechado)
     * @param o fabrica atribuida
     * @return esta fabrica
     */
    FabricaSQLite& operator=(const FabricaSQLite& o);
    ~FabricaSQLite() override;                          ///< a ultima fabrica fecha o banco

    /// @return arquivo do banco de dados
    const std::string& caminho() const;

    /// @return novo banco carregado do arquivo
    Banco* criarBanco() override;
    /// @copydoc Fabrica::criarUsuario
    Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) override;
    /// @copydoc Fabrica::criarSessao
    Sessao* criarSessao(const Usuario& u) override;
    /// @copydoc Fabrica::criarServicoCadastros
    ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco) override;
    /// @copydoc Fabrica::criarServicoEstoque
    ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco) override;

private:
    std::string caminho_;   ///< arquivo do banco de dados
    static int  abertas_;   ///< quantas FabricaSQLite existem (a ultima fecha o banco)
};

#endif
