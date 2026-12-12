/**
 * @file fabrica_sqlite.cpp
 * @brief Implementacao de FabricaSQLite (so usa as interfaces)
 */
#include "fabrica_sqlite.h"
#include "criadores_logica.h"
#include "criadores_dados.h"
#include "criadores_servicos.h"

int FabricaSQLite::abertas_ = 0;

FabricaSQLite::FabricaSQLite(const std::string& caminho) : Fabrica(), caminho_(caminho) {
    abrirBancoDeDados(caminho);   // se lancar, a fabrica nao conta como aberta
    ++abertas_;
}
FabricaSQLite::FabricaSQLite(const FabricaSQLite& o) : Fabrica(), caminho_(o.caminho_) {
    ++abertas_;                   // a copia usa o banco que ja esta aberto
}
FabricaSQLite& FabricaSQLite::operator=(const FabricaSQLite& o) {
    caminho_ = o.caminho_;        // as duas continuam existindo: nada a abrir ou fechar
    return *this;
}
FabricaSQLite::~FabricaSQLite() {
    if (--abertas_ == 0)
        fecharBancoDeDados();
}

const std::string& FabricaSQLite::caminho() const { return caminho_; }

Banco* FabricaSQLite::criarBanco() {
    return novoBancoSQLite();
}
Usuario* FabricaSQLite::criarUsuario(int id, const std::string& nome, Perfil perfil,
                                     int idUnidade) {
    return novoUsuario(id, nome, perfil, idUnidade);
}
Sessao* FabricaSQLite::criarSessao(const Usuario& u) {
    return novaSessao(u);
}
ServicoCadastros* FabricaSQLite::criarServicoCadastros(const Sessao& sessao, Banco& banco) {
    return novoServicoCadastros(sessao, banco);
}
ServicoEstoque* FabricaSQLite::criarServicoEstoque(const Sessao& sessao, Banco& banco) {
    return novoServicoEstoque(sessao, banco);
}
