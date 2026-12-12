/**
 * @file banco_impl.cpp
 * @brief Implementacao de BancoBody e BancoImpl
 */
#include "banco_impl.h"

// ---- BancoBody ----
BancoBody::BancoBody() : Body(), produtos_(), lotes_(), vendas_(),
                         proximoIdLote_(1), proximoIdVenda_(1) {}

BancoBody::~BancoBody() {
    limpar();
}

void BancoBody::limpar() {
    for (size_t i = 0; i < produtos_.size(); ++i) delete produtos_[i];
    for (size_t i = 0; i < lotes_.size(); ++i)    delete lotes_[i];
    for (size_t i = 0; i < vendas_.size(); ++i)   delete vendas_[i];
    produtos_.clear();
    lotes_.clear();
    vendas_.clear();
}

Produto* BancoBody::buscarProduto(const std::string& codigo) {
    for (size_t i = 0; i < produtos_.size(); ++i)
        if (produtos_[i]->codigo() == codigo) return produtos_[i];
    return nullptr;
}
const Produto* BancoBody::buscarProduto(const std::string& codigo) const {
    for (size_t i = 0; i < produtos_.size(); ++i)
        if (produtos_[i]->codigo() == codigo) return produtos_[i];
    return nullptr;
}
void BancoBody::adicionarProduto(const Produto& p) {
    //guarda um produto NOVO (corpo proprio), montado pelos getters da interface:
    //assim o catalogo nao compartilha o corpo com o objeto de quem chamou
    ProdutoImpl* copia = new ProdutoImpl(p.codigo(), p.nome(), p.categoria(),
                                         p.custo(), p.estoqueMinimo());
    if (p.temPreco())
        copia->setPreco(p.preco());
    produtos_.push_back(copia);
}
int BancoBody::quantidadeProdutos() const {
    return (int)produtos_.size();
}
const Produto& BancoBody::produto(int i) const {
    return *produtos_[i];
}

const LoteEstoque& BancoBody::adicionarLote(int idUnidade, const std::string& codigoProduto,
                                            int quantidade, const Data& dataEntrada,
                                            const Data& validade) {
    LoteEstoqueImpl* l = new LoteEstoqueImpl(proximoIdLote_++, idUnidade, codigoProduto,
                                             quantidade, dataEntrada, validade);
    lotes_.push_back(l);
    return *l;          // o lote fica sempre no mesmo lugar da memoria
}
int BancoBody::quantidadeLotes() const {
    return (int)lotes_.size();
}
LoteEstoque& BancoBody::lote(int i) {
    return *lotes_[i];
}
const LoteEstoque& BancoBody::lote(int i) const {
    return *lotes_[i];
}
const LoteEstoque* BancoBody::buscarLote(int id) const {
    for (size_t i = 0; i < lotes_.size(); ++i)
        if (lotes_[i]->id() == id) return lotes_[i];
    return nullptr;
}

int BancoBody::saldoValido(int idUnidade, const std::string& codigoProduto,
                           const Data& hoje) const {
    int total = 0;
    for (size_t i = 0; i < lotes_.size(); ++i) {
        const LoteEstoque& l = *lotes_[i];
        if (l.idUnidade() == idUnidade && l.codigoProduto() == codigoProduto
            && !l.vencido(hoje))
            total += l.saldo();
    }
    return total;
}

const Venda& BancoBody::adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                       int quantidade, const Dinheiro& valorTotal,
                                       const Data& data, int idUsuario) {
    VendaImpl* v = new VendaImpl(proximoIdVenda_++, idUnidade, codigoProduto, quantidade,
                                 valorTotal, data, idUsuario);
    vendas_.push_back(v);
    return *v;
}
int BancoBody::quantidadeVendas() const {
    return (int)vendas_.size();
}
const Venda& BancoBody::venda(int i) const {
    return *vendas_[i];
}

// ---- BancoImpl (handle) ----
BancoImpl::BancoImpl() : Banco(), Handle<BancoBody>() {}
BancoImpl::BancoImpl(const BancoImpl& o) : Banco(), Handle<BancoBody>(o) {}
BancoImpl& BancoImpl::operator=(const BancoImpl& o) {
    Handle<BancoBody>::operator=(o);
    return *this;
}
BancoImpl::~BancoImpl() {}

Produto* BancoImpl::buscarProduto(const std::string& codigo) {
    return pImpl_->buscarProduto(codigo);
}
const Produto* BancoImpl::buscarProduto(const std::string& codigo) const {
    return corpo().buscarProduto(codigo);
}
void BancoImpl::adicionarProduto(const Produto& p) { pImpl_->adicionarProduto(p); }
int BancoImpl::quantidadeProdutos() const { return corpo().quantidadeProdutos(); }
const Produto& BancoImpl::produto(int i) const { return corpo().produto(i); }

const LoteEstoque& BancoImpl::adicionarLote(int idUnidade, const std::string& codigoProduto,
                                            int quantidade, const Data& dataEntrada,
                                            const Data& validade) {
    return pImpl_->adicionarLote(idUnidade, codigoProduto, quantidade, dataEntrada, validade);
}
int BancoImpl::quantidadeLotes() const { return corpo().quantidadeLotes(); }
LoteEstoque& BancoImpl::lote(int i) { return pImpl_->lote(i); }
const LoteEstoque& BancoImpl::lote(int i) const { return corpo().lote(i); }
const LoteEstoque* BancoImpl::buscarLote(int id) const { return corpo().buscarLote(id); }

int BancoImpl::saldoValido(int idUnidade, const std::string& codigoProduto,
                           const Data& hoje) const {
    return corpo().saldoValido(idUnidade, codigoProduto, hoje);
}

const Venda& BancoImpl::adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                       int quantidade, const Dinheiro& valorTotal,
                                       const Data& data, int idUsuario) {
    return pImpl_->adicionarVenda(idUnidade, codigoProduto, quantidade, valorTotal,
                                  data, idUsuario);
}
int BancoImpl::quantidadeVendas() const { return corpo().quantidadeVendas(); }
const Venda& BancoImpl::venda(int i) const { return corpo().venda(i); }
