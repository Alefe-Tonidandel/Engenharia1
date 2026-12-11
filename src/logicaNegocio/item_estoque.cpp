/**
 * @file item_estoque.cpp
 * @brief Implementacao de ItemEstoque e ItemEstoqueBody
 */
#include "item_estoque.h"

// ---- ItemEstoqueBody ----
ItemEstoqueBody::ItemEstoqueBody()
    : Body(), codigoProduto_(), nome_(), quantidade_(0), quantidadeVencida_(0),
      estoqueMinimo_(0), temValidade_(false), validadeMaisProxima_() {}

ItemEstoqueBody::ItemEstoqueBody(const std::string& codigoProduto, const std::string& nome,
                                 int quantidade, int quantidadeVencida, int estoqueMinimo,
                                 bool temValidade, const Data& validadeMaisProxima)
    : Body(), codigoProduto_(codigoProduto), nome_(nome), quantidade_(quantidade),
      quantidadeVencida_(quantidadeVencida), estoqueMinimo_(estoqueMinimo),
      temValidade_(temValidade), validadeMaisProxima_(validadeMaisProxima) {}

ItemEstoqueBody::~ItemEstoqueBody() {}

const std::string& ItemEstoqueBody::codigoProduto() const { return codigoProduto_; }
const std::string& ItemEstoqueBody::nome() const { return nome_; }
int ItemEstoqueBody::quantidade() const { return quantidade_; }
int ItemEstoqueBody::quantidadeVencida() const { return quantidadeVencida_; }
int ItemEstoqueBody::estoqueMinimo() const { return estoqueMinimo_; }
bool ItemEstoqueBody::temValidade() const { return temValidade_; }
const Data& ItemEstoqueBody::validadeMaisProxima() const { return validadeMaisProxima_; }
bool ItemEstoqueBody::abaixoDoMinimo() const { return quantidade_ < estoqueMinimo_; }

// ---- ItemEstoque (handle) ----
ItemEstoque::ItemEstoque() : Handle<ItemEstoqueBody>() {}

ItemEstoque::ItemEstoque(const std::string& codigoProduto, const std::string& nome,
                         int quantidade, int quantidadeVencida, int estoqueMinimo,
                         bool temValidade, const Data& validadeMaisProxima)
    : Handle<ItemEstoqueBody>(new ItemEstoqueBody(codigoProduto, nome, quantidade,
                                                  quantidadeVencida, estoqueMinimo,
                                                  temValidade, validadeMaisProxima)) {}

ItemEstoque::ItemEstoque(const ItemEstoque& o) : Handle<ItemEstoqueBody>(o) {}

ItemEstoque& ItemEstoque::operator=(const ItemEstoque& o) {
    Handle<ItemEstoqueBody>::operator=(o);
    return *this;
}

ItemEstoque::~ItemEstoque() {}

const std::string& ItemEstoque::codigoProduto() const { return pImpl_->codigoProduto(); }
const std::string& ItemEstoque::nome() const { return pImpl_->nome(); }
int ItemEstoque::quantidade() const { return pImpl_->quantidade(); }
int ItemEstoque::quantidadeVencida() const { return pImpl_->quantidadeVencida(); }
int ItemEstoque::estoqueMinimo() const { return pImpl_->estoqueMinimo(); }
bool ItemEstoque::temValidade() const { return pImpl_->temValidade(); }
const Data& ItemEstoque::validadeMaisProxima() const { return pImpl_->validadeMaisProxima(); }
bool ItemEstoque::abaixoDoMinimo() const { return pImpl_->abaixoDoMinimo(); }
