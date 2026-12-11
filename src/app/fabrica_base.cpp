/**
 * @file fabrica_base.cpp
 * @brief Implementacao de FabricaBaseBody
 */
#include "fabrica_base.h"
#include "usuario_impl.h"
#include "sessao_impl.h"
#include "servico_cadastros_impl.h"
#include "servico_estoque_impl.h"
#include "servico_autenticacao_impl.h"
#include "regras_aplicacao.h"

FabricaBaseBody::FabricaBaseBody() : Body() {}
FabricaBaseBody::~FabricaBaseBody() {}

Usuario* FabricaBaseBody::criarUsuario(int id, const std::string& nome, Perfil perfil,
                                       int idUnidade) {
    return new UsuarioImpl(id, nome, perfil, idUnidade);
}
Sessao* FabricaBaseBody::criarSessao(const Usuario& u) {
    return new SessaoImpl(u);
}
ServicoCadastros* FabricaBaseBody::criarServicoCadastros(const Sessao& sessao, Banco& banco) {
    return new ServicoCadastrosGenerico<RegrasAplicacao>(sessao, banco);
}
ServicoEstoque* FabricaBaseBody::criarServicoEstoque(const Sessao& sessao, Banco& banco) {
    return new ServicoEstoqueGenerico<RegrasAplicacao>(sessao, banco);
}
ServicoAutenticacao* FabricaBaseBody::criarServicoAutenticacao(Banco& banco) {
    return new ServicoAutenticacaoImpl(banco);
}
