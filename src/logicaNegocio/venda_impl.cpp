/**
 * @file venda_impl.cpp
 * @brief Implementacao de VendaImpl e VendaBody
 */
#include "venda_impl.h"

// ---- VendaBody ----
VendaBody::VendaBody()
    : Body(), id_(0), idUnidade_(0), codigoProduto_(), quantidade_(0),
      valorTotal_(), data_(), idUsuario_(0) {}
VendaBody::VendaBody(int id, int idUnidade, const std::string& codigoProduto,
                     int quantidade, const Dinheiro& valorTotal, const Data& data,
                     int idUsuario)
    : Body(), id_(id), idUnidade_(idUnidade), codigoProduto_(codigoProduto),
      quantidade_(quantidade), valorTotal_(valorTotal), data_(data),
      idUsuario_(idUsuario) {}
VendaBody::~VendaBody() {}

int VendaBody::id() const { return id_; }
int VendaBody::idUnidade() const { return idUnidade_; }
const std::string& VendaBody::codigoProduto() const { return codigoProduto_; }
int VendaBody::quantidade() const { return quantidade_; }
const Dinheiro& VendaBody::valorTotal() const { return valorTotal_; }
const Data& VendaBody::data() const { return data_; }
int VendaBody::idUsuario() const { return idUsuario_; }

// ---- VendaImpl (handle) ----
VendaImpl::VendaImpl() : Venda(), Handle<VendaBody>() {}
VendaImpl::VendaImpl(int id, int idUnidade, const std::string& codigoProduto,
                     int quantidade, const Dinheiro& valorTotal, const Data& data,
                     int idUsuario)
    : Venda(), Handle<VendaBody>(new VendaBody(id, idUnidade, codigoProduto, quantidade,
                                               valorTotal, data, idUsuario)) {}
VendaImpl::VendaImpl(const VendaImpl& o) : Venda(), Handle<VendaBody>(o) {}
VendaImpl& VendaImpl::operator=(const VendaImpl& o) {
    Handle<VendaBody>::operator=(o);
    return *this;
}
VendaImpl::~VendaImpl() {}

int VendaImpl::id() const { return pImpl_->id(); }
int VendaImpl::idUnidade() const { return pImpl_->idUnidade(); }
const std::string& VendaImpl::codigoProduto() const { return pImpl_->codigoProduto(); }
int VendaImpl::quantidade() const { return pImpl_->quantidade(); }
const Dinheiro& VendaImpl::valorTotal() const { return pImpl_->valorTotal(); }
const Data& VendaImpl::data() const { return pImpl_->data(); }
int VendaImpl::idUsuario() const { return pImpl_->idUsuario(); }
