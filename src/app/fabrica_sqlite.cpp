/**
 * @file fabrica_sqlite.cpp
 * @brief Implementacao de FabricaSQLiteBody e FabricaSQLite
 */
#include "fabrica_sqlite.h"
#include "banco_sqlite.h"
#include "conexao_banco.h"

FabricaSQLiteBody::FabricaSQLiteBody() : FabricaBaseBody() {
    ConexaoBanco::instancia().abrir("bompreco.db");
}
FabricaSQLiteBody::FabricaSQLiteBody(const std::string& caminho) : FabricaBaseBody() {
    ConexaoBanco::instancia().abrir(caminho);
}
FabricaSQLiteBody::~FabricaSQLiteBody() {
    ConexaoBanco::instancia().fechar();
}
Banco* FabricaSQLiteBody::criarBanco() { return new BancoSQLite(); }

FabricaSQLite::FabricaSQLite(const std::string& caminho)
    : FabricaHandle<FabricaSQLiteBody>(new FabricaSQLiteBody(caminho)) {}
FabricaSQLite::FabricaSQLite(const FabricaSQLite& o) : FabricaHandle<FabricaSQLiteBody>(o) {}
FabricaSQLite& FabricaSQLite::operator=(const FabricaSQLite& o) {
    FabricaHandle<FabricaSQLiteBody>::operator=(o);
    return *this;
}
FabricaSQLite::~FabricaSQLite() {}
