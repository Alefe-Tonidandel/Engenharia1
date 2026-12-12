/**
 * @file usuario_impl.cpp
 * @brief Implementacao de UsuarioImpl e UsuarioBody
 */
#include "usuario_impl.h"

// ---- UsuarioBody ----
UsuarioBody::UsuarioBody()
    : Body(), id_(0), nome_(), perfil_(Perfil::OperadorCaixa), idUnidade_(0) {}
UsuarioBody::UsuarioBody(int id, const std::string& nome, Perfil perfil, int idUnidade)
    : Body(), id_(id), nome_(nome), perfil_(perfil), idUnidade_(idUnidade) {}
UsuarioBody::~UsuarioBody() {}

int UsuarioBody::id() const { return id_; }
const std::string& UsuarioBody::nome() const { return nome_; }
Perfil UsuarioBody::perfil() const { return perfil_; }
int UsuarioBody::idUnidade() const { return idUnidade_; }

// ---- UsuarioImpl (handle) ----
UsuarioImpl::UsuarioImpl() : Usuario(), Handle<UsuarioBody>() {}
UsuarioImpl::UsuarioImpl(int id, const std::string& nome, Perfil perfil, int idUnidade)
    : Usuario(), Handle<UsuarioBody>(new UsuarioBody(id, nome, perfil, idUnidade)) {}
UsuarioImpl::UsuarioImpl(const UsuarioImpl& o) : Usuario(), Handle<UsuarioBody>(o) {}
UsuarioImpl& UsuarioImpl::operator=(const UsuarioImpl& o) {
    Handle<UsuarioBody>::operator=(o);
    return *this;
}
UsuarioImpl::~UsuarioImpl() {}

int UsuarioImpl::id() const { return pImpl_->id(); }
const std::string& UsuarioImpl::nome() const { return pImpl_->nome(); }
Perfil UsuarioImpl::perfil() const { return pImpl_->perfil(); }
int UsuarioImpl::idUnidade() const { return pImpl_->idUnidade(); }
