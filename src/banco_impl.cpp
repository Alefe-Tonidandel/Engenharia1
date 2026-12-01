/**
 * @file banco_impl.cpp
 * @brief Implementacao de BancoImpl
 */
#include "banco_impl.h"

BancoImpl::BancoImpl()
    : Banco(), produtos_(), lotes_(), vendas_(), proximoIdLote_(1), proximoIdVenda_(1) {}

BancoImpl::BancoImpl(const BancoImpl& o)
    : Banco(), produtos_(), lotes_(), vendas_(), proximoIdLote_(1), proximoIdVenda_(1) {
    copiarDe(o);
}

BancoImpl& BancoImpl::operator=(const BancoImpl& o) {
    if (this != &o) {
        limpar();          // apaga o que este banco tinha
        copiarDe(o);       // e cria copias novas do que o tem
    }
    return *this;
}

BancoImpl::~BancoImpl() {
    limpar();
}

void BancoImpl::limpar() {
    for (size_t i = 0; i < produtos_.size(); ++i) delete produtos_[i];
    for (size_t i = 0; i < lotes_.size(); ++i)    delete lotes_[i];
    for (size_t i = 0; i < vendas_.size(); ++i)   delete vendas_[i];
    produtos_.clear();
    lotes_.clear();
    vendas_.clear();
}

void BancoImpl::copiarDe(const BancoImpl& o) {
    // new X(*ptr) usa o construtor de copia de X: cada objeto ganha um gemeo novo
    for (size_t i = 0; i < o.produtos_.size(); ++i)
        produtos_.push_back(new ProdutoImpl(*o.produtos_[i]));
    for (size_t i = 0; i < o.lotes_.size(); ++i)
        lotes_.push_back(new LoteEstoqueImpl(*o.lotes_[i]));
    for (size_t i = 0; i < o.vendas_.size(); ++i)
        vendas_.push_back(new VendaImpl(*o.vendas_[i]));
    proximoIdLote_  = o.proximoIdLote_;
    proximoIdVenda_ = o.proximoIdVenda_;
}

Produto* BancoImpl::buscarProduto(const std::string& codigo) {
    for (size_t i = 0; i < produtos_.size(); ++i)
        if (produtos_[i]->codigo() == codigo) return produtos_[i];
    return nullptr;
}

const Produto* BancoImpl::buscarProduto(const std::string& codigo) const {
    for (size_t i = 0; i < produtos_.size(); ++i)
        if (produtos_[i]->codigo() == codigo) return produtos_[i];
    return nullptr;
}

void BancoImpl::adicionarProduto(const Produto& p) {
    // guarda uma copia concreta, montada pelos getters da interface
    ProdutoImpl* copia = new ProdutoImpl(p.codigo(), p.nome(), p.categoria(),
                                         p.custo(), p.estoqueMinimo());
    if (p.temPreco())
        copia->setPreco(p.preco());
    produtos_.push_back(copia);
}

int BancoImpl::quantidadeProdutos() const {
    return (int)produtos_.size();
}

const Produto& BancoImpl::produto(int i) const {
    return *produtos_[i];
}

const LoteEstoque& BancoImpl::adicionarLote(int idUnidade, const std::string& codigoProduto,
                                            int quantidade, const Data& dataEntrada,
                                            const Data& validade) {
    LoteEstoqueImpl* l = new LoteEstoqueImpl(proximoIdLote_++, idUnidade, codigoProduto,
                                             quantidade, dataEntrada, validade);
    lotes_.push_back(l);
    return *l;          // o lote fica sempre no mesmo lugar da memoria
}

int BancoImpl::quantidadeLotes() const {
    return (int)lotes_.size();
}

LoteEstoque& BancoImpl::lote(int i) {
    return *lotes_[i];
}

const LoteEstoque& BancoImpl::lote(int i) const {
    return *lotes_[i];
}

const LoteEstoque* BancoImpl::buscarLote(int id) const {
    for (size_t i = 0; i < lotes_.size(); ++i)
        if (lotes_[i]->id() == id) return lotes_[i];
    return nullptr;
}

int BancoImpl::saldoValido(int idUnidade, const std::string& codigoProduto,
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

const Venda& BancoImpl::adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                       int quantidade, const Dinheiro& valorTotal,
                                       const Data& data, int idUsuario) {
    VendaImpl* v = new VendaImpl(proximoIdVenda_++, idUnidade, codigoProduto, quantidade,
                                 valorTotal, data, idUsuario);
    vendas_.push_back(v);
    return *v;
}

int BancoImpl::quantidadeVendas() const {
    return (int)vendas_.size();
}

const Venda& BancoImpl::venda(int i) const {
    return *vendas_[i];
}