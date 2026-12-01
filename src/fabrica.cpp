#include "fabrica.h"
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

// ---- Fabrica (handle) ----
Fabrica::Fabrica() : Handle<FabricaBody>() {}
Fabrica::Fabrica(const Fabrica& o) : Handle<FabricaBody>(o) {}
Fabrica& Fabrica::operator=(const Fabrica& o) {
    Handle<FabricaBody>::operator=(o);
    return *this;
}
Fabrica::~Fabrica() {}

Banco* Fabrica::criarBanco() { return pImpl_->criarBanco(); }
Usuario* Fabrica::criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) {
    return pImpl_->criarUsuario(id, nome, perfil, idUnidade);
}
Sessao* Fabrica::criarSessao(const Usuario& u) { return pImpl_->criarSessao(u); }
ServicoCadastros* Fabrica::criarServicoCadastros(const Sessao& sessao, Banco& banco) {
    return pImpl_->criarServicoCadastros(sessao, banco);
}
ServicoEstoque* Fabrica::criarServicoEstoque(const Sessao& sessao, Banco& banco) {
    return pImpl_->criarServicoEstoque(sessao, banco);
}
