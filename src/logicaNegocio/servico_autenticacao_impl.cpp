/**
 * @file servico_autenticacao_impl.cpp
 * @brief Implementacao de ServicoAutenticacaoBody e ServicoAutenticacaoImpl
 */
#include "servico_autenticacao_impl.h"
#include <cstdint>
#include <cstdio>
#include "sessao_impl.h"

typedef Resultado<std::shared_ptr<Sessao> > ResSessao;

// ---- ServicoAutenticacaoBody ----
ServicoAutenticacaoBody::ServicoAutenticacaoBody() : Body(), banco_(nullptr) {}
ServicoAutenticacaoBody::ServicoAutenticacaoBody(Banco& banco) : Body(), banco_(&banco) {}
ServicoAutenticacaoBody::~ServicoAutenticacaoBody() {}

ResSessao ServicoAutenticacaoBody::entrar(const std::string& login, const std::string& senha) {
    if (login.empty() || senha.empty())
        return ResSessao::falha(Erro::CampoVazio, "Informe login e senha");
    const Usuario* u = banco_ ? banco_->buscarUsuarioPorLogin(login) : nullptr;
    // mesma mensagem para login inexistente e senha errada
    if (!u || banco_->hashSenha(u->id()) != ServicoAutenticacaoImpl::calcularHash(login, senha))
        return ResSessao::falha(Erro::CredenciaisInvalidas, "Login ou senha invalidos");
    return ResSessao::sucesso(std::make_shared<SessaoImpl>(*u));
}

// ---- ServicoAutenticacaoImpl (handle) ----
ServicoAutenticacaoImpl::ServicoAutenticacaoImpl()
    : ServicoAutenticacao(), Handle<ServicoAutenticacaoBody>() {}
ServicoAutenticacaoImpl::ServicoAutenticacaoImpl(Banco& banco)
    : ServicoAutenticacao(), Handle<ServicoAutenticacaoBody>(new ServicoAutenticacaoBody(banco)) {}
ServicoAutenticacaoImpl::ServicoAutenticacaoImpl(const ServicoAutenticacaoImpl& o)
    : ServicoAutenticacao(), Handle<ServicoAutenticacaoBody>(o) {}
ServicoAutenticacaoImpl& ServicoAutenticacaoImpl::operator=(const ServicoAutenticacaoImpl& o) {
    Handle<ServicoAutenticacaoBody>::operator=(o);
    return *this;
}
ServicoAutenticacaoImpl::~ServicoAutenticacaoImpl() {}

ResSessao ServicoAutenticacaoImpl::entrar(const std::string& login, const std::string& senha) {
    return pImpl_->entrar(login, senha);
}

std::string ServicoAutenticacaoImpl::calcularHash(const std::string& login,
                                                  const std::string& senha) {
    const std::string texto = "bompreco:" + login + ":" + senha;
    std::uint64_t h = 14695981039346656037ULL;          // FNV offset basis
    for (unsigned char c : texto) {
        h ^= c;
        h *= 1099511628211ULL;                          // FNV prime
    }
    char hex[17];
    std::snprintf(hex, sizeof(hex), "%016llx", static_cast<unsigned long long>(h));
    return std::string(hex);
}
