/**
 * @file sessao_impl.cpp
 * @brief Implementacao de SessaoImpl e SessaoBody
 */
#include "sessao_impl.h"

// ---- SessaoBody ----
SessaoBody::SessaoBody() : Body(), usuario_() {}
SessaoBody::SessaoBody(const Usuario& u)
    : Body(), usuario_(u.id(), u.nome(), u.perfil(), u.idUnidade()) {}
SessaoBody::~SessaoBody() {}

const Usuario& SessaoBody::usuario() const { return usuario_; }

// ---- SessaoImpl (handle) ----
SessaoImpl::SessaoImpl() : Sessao(), Handle<SessaoBody>() {}
SessaoImpl::SessaoImpl(const Usuario& u) : Sessao(), Handle<SessaoBody>(new SessaoBody(u)) {}
SessaoImpl::SessaoImpl(const SessaoImpl& o) : Sessao(), Handle<SessaoBody>(o) {}
SessaoImpl& SessaoImpl::operator=(const SessaoImpl& o) {
    Handle<SessaoBody>::operator=(o);
    return *this;
}
SessaoImpl::~SessaoImpl() {}

const Usuario& SessaoImpl::usuario() const { return pImpl_->usuario(); }
