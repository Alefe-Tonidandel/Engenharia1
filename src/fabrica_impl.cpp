#include "fabrica_impl.h"
#include "banco_impl.h"
#include "usuario_impl.h"
#include "sessao_impl.h"
#include "servico_cadastros_impl.h"
#include "servico_estoque_impl.h"

FabricaImpl::FabricaImpl() : Fabrica() {}
FabricaImpl::FabricaImpl(const FabricaImpl&) : Fabrica() {}
FabricaImpl& FabricaImpl::operator=(const FabricaImpl&) { return *this; }
FabricaImpl::~FabricaImpl() {}

Banco* FabricaImpl::criarBanco() {
    return new BancoImpl();
}

Usuario* FabricaImpl::criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) {
    return new UsuarioImpl(id, nome, perfil, idUnidade);
}

Sessao* FabricaImpl::criarSessao(const Usuario& u) {
    return new SessaoImpl(u);
}

ServicoCadastros* FabricaImpl::criarServicoCadastros(const Sessao& sessao, Banco& banco) {
    return new ServicoCadastrosImpl(sessao, banco);
}

ServicoEstoque* FabricaImpl::criarServicoEstoque(const Sessao& sessao, Banco& banco) {
    return new ServicoEstoqueImpl(sessao, banco);
}
