/**
 * @file banco_impl.cpp
 * @brief Implementacao de BancoBody e BancoImpl
 */
#include "banco_impl.h"
#include <algorithm>

// ---- BancoBody ----
BancoBody::BancoBody() : Body(), produtos_(), lotes_(), vendas_(), usuarios_(),
                         proximoIdLote_(1), proximoIdVenda_(1) {}

BancoBody::~BancoBody() {
    limpar();
}

void BancoBody::limpar() {
    for (size_t i = 0; i < produtos_.size(); ++i) delete produtos_[i];
    for (size_t i = 0; i < lotes_.size(); ++i)    delete lotes_[i];
    for (size_t i = 0; i < vendas_.size(); ++i)   delete vendas_[i];
    for (size_t i = 0; i < usuarios_.size(); ++i) delete usuarios_[i].usuario;
    produtos_.clear();
    lotes_.clear();
    vendas_.clear();
    usuarios_.clear();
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
const Produto& BancoBody::adicionarProduto(const DadosProduto& d) {
    ProdutoImpl* p = new ProdutoImpl(d.codigo, d.nome, d.categoria, d.custo, d.estoqueMinimo);
    produtos_.push_back(p);
    return *p;
}
const Produto& BancoBody::carregarProduto(const Produto& p) {
    // corpo proprio, montado pelos getters da interface: o catalogo nao
    // compartilha o corpo com o objeto de quem chamou
    ProdutoImpl* copia = new ProdutoImpl(p.codigo(), p.nome(), p.categoria(),
                                         p.custo(), p.estoqueMinimo());
    if (p.temPreco())
        copia->setPreco(p.preco());
    produtos_.push_back(copia);
    return *copia;
}
int BancoBody::quantidadeProdutos() const {
    return static_cast<int>(produtos_.size());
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
const LoteEstoque& BancoBody::carregarLote(const LoteEstoque& o) {
    LoteEstoqueImpl* l = new LoteEstoqueImpl(o.id(), o.idUnidade(), o.codigoProduto(),
                                             o.quantidadeInicial(), o.saldo(),
                                             o.dataEntrada(), o.validade());
    lotes_.push_back(l);
    proximoIdLote_ = std::max(proximoIdLote_, o.id() + 1);
    return *l;
}
int BancoBody::quantidadeLotes() const {
    return static_cast<int>(lotes_.size());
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
int BancoBody::proximoIdLote() const { return proximoIdLote_; }

const Venda& BancoBody::adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                       int quantidade, const Dinheiro& valorTotal,
                                       const Data& data, int idUsuario) {
    VendaImpl* v = new VendaImpl(proximoIdVenda_++, idUnidade, codigoProduto, quantidade,
                                 valorTotal, data, idUsuario);
    vendas_.push_back(v);
    return *v;
}
const Venda& BancoBody::carregarVenda(const Venda& o) {
    VendaImpl* v = new VendaImpl(o.id(), o.idUnidade(), o.codigoProduto(), o.quantidade(),
                                 o.valorTotal(), o.data(), o.idUsuario());
    vendas_.push_back(v);
    proximoIdVenda_ = std::max(proximoIdVenda_, o.id() + 1);
    return *v;
}
int BancoBody::quantidadeVendas() const {
    return static_cast<int>(vendas_.size());
}
const Venda& BancoBody::venda(int i) const {
    return *vendas_[i];
}
int BancoBody::proximoIdVenda() const { return proximoIdVenda_; }

const Usuario& BancoBody::adicionarUsuario(const DadosUsuario& d, const std::string& hashSenha) {
    for (size_t i = 0; i < usuarios_.size(); ++i)
        if (usuarios_[i].usuario->id() == d.id || usuarios_[i].login == d.login)
            throw ErroPersistencia("Usuario com o mesmo id ou login ja existe");
    RegistroUsuario r;
    r.usuario = new UsuarioImpl(d.id, d.nome, d.perfil, d.idUnidade);
    r.login = d.login;
    r.hashSenha = hashSenha;
    usuarios_.push_back(r);
    return *r.usuario;
}
const Usuario* BancoBody::buscarUsuarioPorLogin(const std::string& login) const {
    for (size_t i = 0; i < usuarios_.size(); ++i)
        if (usuarios_[i].login == login) return usuarios_[i].usuario;
    return nullptr;
}
std::string BancoBody::hashSenha(int idUsuario) const {
    for (size_t i = 0; i < usuarios_.size(); ++i)
        if (usuarios_[i].usuario->id() == idUsuario) return usuarios_[i].hashSenha;
    return std::string();
}
int BancoBody::quantidadeUsuarios() const {
    return static_cast<int>(usuarios_.size());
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
const Produto& BancoImpl::adicionarProduto(const DadosProduto& d) { return pImpl_->adicionarProduto(d); }
void BancoImpl::atualizarProduto(const Produto&) {}
const Produto& BancoImpl::carregarProduto(const Produto& p) { return pImpl_->carregarProduto(p); }
int BancoImpl::quantidadeProdutos() const { return corpo().quantidadeProdutos(); }
const Produto& BancoImpl::produto(int i) const { return corpo().produto(i); }

const LoteEstoque& BancoImpl::adicionarLote(int idUnidade, const std::string& codigoProduto,
                                            int quantidade, const Data& dataEntrada,
                                            const Data& validade) {
    return pImpl_->adicionarLote(idUnidade, codigoProduto, quantidade, dataEntrada, validade);
}
void BancoImpl::atualizarLote(const LoteEstoque&) {}
const LoteEstoque& BancoImpl::carregarLote(const LoteEstoque& l) { return pImpl_->carregarLote(l); }
int BancoImpl::quantidadeLotes() const { return corpo().quantidadeLotes(); }
LoteEstoque& BancoImpl::lote(int i) { return pImpl_->lote(i); }
const LoteEstoque& BancoImpl::lote(int i) const { return corpo().lote(i); }
const LoteEstoque* BancoImpl::buscarLote(int id) const { return corpo().buscarLote(id); }
int BancoImpl::proximoIdLote() const { return corpo().proximoIdLote(); }

const Venda& BancoImpl::adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                       int quantidade, const Dinheiro& valorTotal,
                                       const Data& data, int idUsuario) {
    return pImpl_->adicionarVenda(idUnidade, codigoProduto, quantidade, valorTotal,
                                  data, idUsuario);
}
const Venda& BancoImpl::carregarVenda(const Venda& v) { return pImpl_->carregarVenda(v); }
int BancoImpl::quantidadeVendas() const { return corpo().quantidadeVendas(); }
const Venda& BancoImpl::venda(int i) const { return corpo().venda(i); }
int BancoImpl::proximoIdVenda() const { return corpo().proximoIdVenda(); }

const Usuario& BancoImpl::adicionarUsuario(const DadosUsuario& d, const std::string& hashSenha) {
    return pImpl_->adicionarUsuario(d, hashSenha);
}
const Usuario* BancoImpl::buscarUsuarioPorLogin(const std::string& login) const {
    return corpo().buscarUsuarioPorLogin(login);
}
std::string BancoImpl::hashSenha(int idUsuario) const { return corpo().hashSenha(idUsuario); }
int BancoImpl::quantidadeUsuarios() const { return corpo().quantidadeUsuarios(); }

void BancoImpl::iniciarTransacao() {}
void BancoImpl::confirmarTransacao() {}
void BancoImpl::desfazerTransacao() {}
