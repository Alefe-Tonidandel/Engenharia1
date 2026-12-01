/**
 * @file fabrica_impl.cpp
 * @brief Implementacao de FabricaBody e FabricaImpl
 */
#include "fabrica_impl.h"
#include "banco_impl.h"
#include "usuario_impl.h"
#include "sessao_impl.h"
#include "servico_cadastros_impl.h"
#include "servico_estoque_impl.h"

// ---- FabricaBody ----
FabricaBody::FabricaBody() : Body() {}
FabricaBody::~FabricaBody() {}

Banco* FabricaBody::criarBanco() {
    return new BancoImpl();
}
Usuario* FabricaBody::criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) {
    return new UsuarioImpl(id, nome, perfil, idUnidade);
}
Sessao* FabricaBody::criarSessao(const Usuario& u) {
    return new SessaoImpl(u);
}
ServicoCadastros* FabricaBody::criarServicoCadastros(const Sessao& sessao, Banco& banco) {
    return new ServicoCadastrosImpl(sessao, banco);
}
ServicoEstoque* FabricaBody::criarServicoEstoque(const Sessao& sessao, Banco& banco) {
    return new ServicoEstoqueImpl(sessao, banco);
}

// ---- FabricaImpl (handle) ----
FabricaImpl::FabricaImpl() : Fabrica(), Handle<FabricaBody>() {}
FabricaImpl::FabricaImpl(const FabricaImpl& o) : Fabrica(), Handle<FabricaBody>(o) {}
FabricaImpl& FabricaImpl::operator=(const FabricaImpl& o) {
    Handle<FabricaBody>::operator=(o);
    return *this;
}
FabricaImpl::~FabricaImpl() {}

Banco* FabricaImpl::criarBanco() { return pImpl_->criarBanco(); }
Usuario* FabricaImpl::criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) {
    return pImpl_->criarUsuario(id, nome, perfil, idUnidade);
}
Sessao* FabricaImpl::criarSessao(const Usuario& u) { return pImpl_->criarSessao(u); }
ServicoCadastros* FabricaImpl::criarServicoCadastros(const Sessao& sessao, Banco& banco) {
    return pImpl_->criarServicoCadastros(sessao, banco);
}
ServicoEstoque* FabricaImpl::criarServicoEstoque(const Sessao& sessao, Banco& banco) {
    return pImpl_->criarServicoEstoque(sessao, banco);
}
