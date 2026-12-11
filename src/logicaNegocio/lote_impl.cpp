/**
 * @file lote_impl.cpp
 * @brief Implementacao de LoteEstoqueBody e LoteEstoqueImpl
 */
#include "lote_impl.h"

// ---- LoteEstoqueBody ----
LoteEstoqueBody::LoteEstoqueBody()
    : Body(), id_(0), idUnidade_(0), codigoProduto_(), quantidadeInicial_(0),
      saldo_(0), dataEntrada_(), validade_() {}
LoteEstoqueBody::LoteEstoqueBody(int id, int idUnidade, const std::string& codigoProduto,
                                 int quantidade, const Data& dataEntrada, const Data& validade)
    : Body(), id_(id), idUnidade_(idUnidade), codigoProduto_(codigoProduto),
      quantidadeInicial_(quantidade), saldo_(quantidade),
      dataEntrada_(dataEntrada), validade_(validade) {}
LoteEstoqueBody::LoteEstoqueBody(int id, int idUnidade, const std::string& codigoProduto,
                                 int quantidadeInicial, int saldo,
                                 const Data& dataEntrada, const Data& validade)
    : Body(), id_(id), idUnidade_(idUnidade), codigoProduto_(codigoProduto),
      quantidadeInicial_(quantidadeInicial), saldo_(saldo),
      dataEntrada_(dataEntrada), validade_(validade) {}
LoteEstoqueBody::~LoteEstoqueBody() {}

int LoteEstoqueBody::id() const { return id_; }
int LoteEstoqueBody::idUnidade() const { return idUnidade_; }
const std::string& LoteEstoqueBody::codigoProduto() const { return codigoProduto_; }
int LoteEstoqueBody::quantidadeInicial() const { return quantidadeInicial_; }
int LoteEstoqueBody::saldo() const { return saldo_; }
const Data& LoteEstoqueBody::dataEntrada() const { return dataEntrada_; }
const Data& LoteEstoqueBody::validade() const { return validade_; }

bool LoteEstoqueBody::vencido(const Data& hoje) const { return validade_ < hoje; }
void LoteEstoqueBody::baixar(int quantidade) { saldo_ -= quantidade; }

// ---- LoteEstoqueImpl (handle) ----
LoteEstoqueImpl::LoteEstoqueImpl() : LoteEstoque(), Handle<LoteEstoqueBody>() {}
LoteEstoqueImpl::LoteEstoqueImpl(int id, int idUnidade, const std::string& codigoProduto,
                                 int quantidade, const Data& dataEntrada, const Data& validade)
    : LoteEstoque(), Handle<LoteEstoqueBody>(new LoteEstoqueBody(id, idUnidade, codigoProduto,
                                                                 quantidade, dataEntrada,
                                                                 validade)) {}
LoteEstoqueImpl::LoteEstoqueImpl(int id, int idUnidade, const std::string& codigoProduto,
                                 int quantidadeInicial, int saldo,
                                 const Data& dataEntrada, const Data& validade)
    : LoteEstoque(), Handle<LoteEstoqueBody>(new LoteEstoqueBody(id, idUnidade, codigoProduto,
                                                                 quantidadeInicial, saldo,
                                                                 dataEntrada, validade)) {}
LoteEstoqueImpl::LoteEstoqueImpl(const LoteEstoqueImpl& o)
    : LoteEstoque(), Handle<LoteEstoqueBody>(o) {}
LoteEstoqueImpl& LoteEstoqueImpl::operator=(const LoteEstoqueImpl& o) {
    Handle<LoteEstoqueBody>::operator=(o);
    return *this;
}
LoteEstoqueImpl::~LoteEstoqueImpl() {}

int LoteEstoqueImpl::id() const { return pImpl_->id(); }
int LoteEstoqueImpl::idUnidade() const { return pImpl_->idUnidade(); }
const std::string& LoteEstoqueImpl::codigoProduto() const { return pImpl_->codigoProduto(); }
int LoteEstoqueImpl::quantidadeInicial() const { return pImpl_->quantidadeInicial(); }
int LoteEstoqueImpl::saldo() const { return pImpl_->saldo(); }
const Data& LoteEstoqueImpl::dataEntrada() const { return pImpl_->dataEntrada(); }
const Data& LoteEstoqueImpl::validade() const { return pImpl_->validade(); }

bool LoteEstoqueImpl::vencido(const Data& hoje) const { return pImpl_->vencido(hoje); }
void LoteEstoqueImpl::baixar(int quantidade) { pImpl_->baixar(quantidade); }
