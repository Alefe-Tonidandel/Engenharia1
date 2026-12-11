/**
 * @file produto_impl.cpp
 * @brief Implementacao de ProdutoImpl e ProdutoBody
 */
#include "produto_impl.h"

// ---- ProdutoBody ----
ProdutoBody::ProdutoBody()
    : Body(), codigo_(), nome_(), categoria_(), custo_(), preco_(), estoqueMinimo_(0) {}
ProdutoBody::ProdutoBody(const std::string& codigo, const std::string& nome,
                         const std::string& categoria, const Dinheiro& custo,
                         int estoqueMinimo)
    : Body(), codigo_(codigo), nome_(nome), categoria_(categoria),
      custo_(custo), preco_(), estoqueMinimo_(estoqueMinimo) {}
ProdutoBody::~ProdutoBody() {}

const std::string& ProdutoBody::codigo() const { return codigo_; }
const std::string& ProdutoBody::nome() const { return nome_; }
const std::string& ProdutoBody::categoria() const { return categoria_; }
const Dinheiro& ProdutoBody::custo() const { return custo_; }
const Dinheiro& ProdutoBody::preco() const { return preco_; }
int ProdutoBody::estoqueMinimo() const { return estoqueMinimo_; }

bool ProdutoBody::temPreco() const { return preco_.centavos() > 0; }
void ProdutoBody::setPreco(const Dinheiro& preco) { preco_ = preco; }

// ---- ProdutoImpl (handle) ----
ProdutoImpl::ProdutoImpl() : Produto(), Handle<ProdutoBody>() {}
ProdutoImpl::ProdutoImpl(const std::string& codigo, const std::string& nome,
                         const std::string& categoria, const Dinheiro& custo,
                         int estoqueMinimo)
    : Produto(), Handle<ProdutoBody>(new ProdutoBody(codigo, nome, categoria,
                                                     custo, estoqueMinimo)) {}
ProdutoImpl::ProdutoImpl(const ProdutoImpl& o) : Produto(), Handle<ProdutoBody>(o) {}
ProdutoImpl& ProdutoImpl::operator=(const ProdutoImpl& o) {
    Handle<ProdutoBody>::operator=(o);
    return *this;
}
ProdutoImpl::~ProdutoImpl() {}

const std::string& ProdutoImpl::codigo() const { return pImpl_->codigo(); }
const std::string& ProdutoImpl::nome() const { return pImpl_->nome(); }
const std::string& ProdutoImpl::categoria() const { return pImpl_->categoria(); }
const Dinheiro& ProdutoImpl::custo() const { return pImpl_->custo(); }
const Dinheiro& ProdutoImpl::preco() const { return pImpl_->preco(); }
int ProdutoImpl::estoqueMinimo() const { return pImpl_->estoqueMinimo(); }

bool ProdutoImpl::temPreco() const { return pImpl_->temPreco(); }
void ProdutoImpl::setPreco(const Dinheiro& preco) { pImpl_->setPreco(preco); }
