/**
 * @file fabrica_memoria.cpp
 * @brief Implementacao de FabricaMemoria (so usa as interfaces)
 */
#include "fabrica_memoria.h"
#include "criadores_logica.h"
#include "criadores_dados.h"
#include "criadores_servicos.h"

// a fabrica nao tem atributos: a forma canonica nao tem o que copiar
FabricaMemoria::FabricaMemoria() : Fabrica() {}
FabricaMemoria::FabricaMemoria(const FabricaMemoria&) : Fabrica() {}
FabricaMemoria& FabricaMemoria::operator=(const FabricaMemoria&) { return *this; }
FabricaMemoria::~FabricaMemoria() {}

Banco* FabricaMemoria::criarBanco() {
    return novoBancoEmMemoria();
}
Usuario* FabricaMemoria::criarUsuario(int id, const std::string& nome, Perfil perfil,
                                      int idUnidade) {
    return novoUsuario(id, nome, perfil, idUnidade);
}
Sessao* FabricaMemoria::criarSessao(const Usuario& u) {
    return novaSessao(u);
}
ServicoCadastros* FabricaMemoria::criarServicoCadastros(const Sessao& sessao, Banco& banco) {
    return novoServicoCadastros(sessao, banco);
}
ServicoEstoque* FabricaMemoria::criarServicoEstoque(const Sessao& sessao, Banco& banco) {
    return novoServicoEstoque(sessao, banco);
}
