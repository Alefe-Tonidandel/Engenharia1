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
    explicit FabricaSQLiteBody(const std::string& caminho); ///< abre o arquivo (ou ":memory:")
    ~FabricaSQLiteBody() override;                     ///< fecha a conexao
    Banco* criarBanco() override;                      ///< novo BancoSQLite carregado do arquivo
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
    FabricaSQLite(const FabricaSQLite& o);            ///< compartilha o corpo
    FabricaSQLite& operator=(const FabricaSQLite& o); ///< compartilha o corpo
    ~FabricaSQLite() override;                        ///< destrutor
};

#endif
