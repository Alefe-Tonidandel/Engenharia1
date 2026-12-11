/**
 * @file fabrica_sqlite.h
 * @brief Familia SQLite da Abstract Factory: FabricaSQLiteBody e FabricaSQLite
 */
#ifndef FABRICA_SQLITE_H
#define FABRICA_SQLITE_H

#include <string>
#include "fabrica_base.h"

/**
 * @brief Corpo da familia SQLite: abre a conexao e cria BancoSQLite
 */
class FabricaSQLiteBody : public FabricaBaseBody {
public:
    FabricaSQLiteBody();                               ///< usa o arquivo "bompreco.db"
    /// @copydoc FabricaSQLite::FabricaSQLite(const std::string&)
    explicit FabricaSQLiteBody(const std::string& caminho);
    ~FabricaSQLiteBody() override;                     ///< fecha a conexao
    /// @return novo BancoSQLite carregado do arquivo
    Banco* criarBanco() override;
};

/**
 * @brief Fabrica concreta da familia SQLite (dados persistentes)
 * @details Abre o Singleton ConexaoBanco no construtor e o fecha quando a
 *          ultima copia da fabrica e destruida. Os bancos criados devem ser
 *          apagados antes da fabrica.
 */
class FabricaSQLite : public FabricaHandle<FabricaSQLiteBody> {
public:
    /**
     * @brief Abre o banco
     * @param caminho arquivo .db (criado se nao existir) ou ":memory:"
     * @throw ErroPersistencia se o banco nao puder ser aberto
     */
    explicit FabricaSQLite(const std::string& caminho);
    /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o fabrica copiada
     */
    FabricaSQLite(const FabricaSQLite& o);
    /**
     * @brief Atribuicao (compartilha o corpo)
     * @param o fabrica atribuida
     * @return esta fabrica
     */
    FabricaSQLite& operator=(const FabricaSQLite& o);
    ~FabricaSQLite() override;                        ///< destrutor
};

#endif
