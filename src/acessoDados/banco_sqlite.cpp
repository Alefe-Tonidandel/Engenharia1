/**
 * @file banco_sqlite.cpp
 * @brief Implementacao de BancoSQLiteBody e BancoSQLite
 */
#include "banco_sqlite.h"
#include <QSqlDatabase>
#include <QSqlError>
#include "conexao_banco.h"

// ---- BancoSQLiteBody ----
BancoSQLiteBody::BancoSQLiteBody()
    : Body(), cache_(), produtos_(), lotes_(), vendas_(), usuarios_(), emTransacao_(false) {
    carregar();
}

BancoSQLiteBody::~BancoSQLiteBody() {
    if (emTransacao_ && ConexaoBanco::instancia().aberta())
        ConexaoBanco::instancia().banco().rollback();
}

void BancoSQLiteBody::carregar() {
    BancoImpl novo;
    std::vector<ProdutoImpl> ps = produtos_.carregarTodos();
    for (size_t i = 0; i < ps.size(); ++i) novo.carregarProduto(ps[i]);
    std::vector<LoteEstoqueImpl> ls = lotes_.carregarTodos();
    for (size_t i = 0; i < ls.size(); ++i) novo.carregarLote(ls[i]);
    std::vector<VendaImpl> vs = vendas_.carregarTodos();
    for (size_t i = 0; i < vs.size(); ++i) novo.carregarVenda(vs[i]);
    std::vector<MapperUsuario::Registro> us = usuarios_.carregarTodos();
    for (size_t i = 0; i < us.size(); ++i) {
        const Usuario& u = us[i].usuario;
        DadosUsuario d = {u.id(), u.nome(), u.perfil(), u.idUnidade(), us[i].login};
        novo.adicionarUsuario(d, us[i].hashSenha);
    }
    cache_ = novo;   // so troca o identity map se tudo foi lido
}

Produto* BancoSQLiteBody::buscarProduto(const std::string& codigo) {
    return cache_.buscarProduto(codigo);
}
const Produto* BancoSQLiteBody::buscarProduto(const std::string& codigo) const {
    return cache_.buscarProduto(codigo);
}
const Produto& BancoSQLiteBody::adicionarProduto(const DadosProduto& d) {
    ProdutoImpl novo(d.codigo, d.nome, d.categoria, d.custo, d.estoqueMinimo);
    produtos_.inserir(novo);               // primeiro o SQLite...
    return cache_.carregarProduto(novo);   // ...depois o identity map
}
void BancoSQLiteBody::atualizarProduto(const Produto& p) { produtos_.atualizar(p); }
int BancoSQLiteBody::quantidadeProdutos() const { return cache_.quantidadeProdutos(); }
const Produto& BancoSQLiteBody::produto(int i) const { return cache_.produto(i); }

const LoteEstoque& BancoSQLiteBody::adicionarLote(int idUnidade, const std::string& codigoProduto,
                                                  int quantidade, const Data& dataEntrada,
                                                  const Data& validade) {
    LoteEstoqueImpl novo(cache_.proximoIdLote(), idUnidade, codigoProduto, quantidade,
                         dataEntrada, validade);
    lotes_.inserir(novo);
    return cache_.carregarLote(novo);
}
void BancoSQLiteBody::atualizarLote(const LoteEstoque& l) { lotes_.atualizar(l); }
int BancoSQLiteBody::quantidadeLotes() const { return cache_.quantidadeLotes(); }
LoteEstoque& BancoSQLiteBody::lote(int i) { return cache_.lote(i); }
const LoteEstoque& BancoSQLiteBody::lote(int i) const { return cache_.lote(i); }
const LoteEstoque* BancoSQLiteBody::buscarLote(int id) const { return cache_.buscarLote(id); }

const Venda& BancoSQLiteBody::adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                             int quantidade, const Dinheiro& valorTotal,
                                             const Data& data, int idUsuario) {
    VendaImpl nova(cache_.proximoIdVenda(), idUnidade, codigoProduto, quantidade,
                   valorTotal, data, idUsuario);
    vendas_.inserir(nova);
    return cache_.carregarVenda(nova);
}
int BancoSQLiteBody::quantidadeVendas() const { return cache_.quantidadeVendas(); }
const Venda& BancoSQLiteBody::venda(int i) const { return cache_.venda(i); }

const Usuario& BancoSQLiteBody::adicionarUsuario(const DadosUsuario& d,
                                                 const std::string& hashSenha) {
    usuarios_.inserir(d, hashSenha);
    return cache_.adicionarUsuario(d, hashSenha);
}
const Usuario* BancoSQLiteBody::buscarUsuarioPorLogin(const std::string& login) const {
    return cache_.buscarUsuarioPorLogin(login);
}
std::string BancoSQLiteBody::hashSenha(int idUsuario) const { return cache_.hashSenha(idUsuario); }
int BancoSQLiteBody::quantidadeUsuarios() const { return cache_.quantidadeUsuarios(); }

void BancoSQLiteBody::iniciarTransacao() {
    if (!ConexaoBanco::instancia().banco().transaction())
        throw ErroPersistencia("Nao foi possivel iniciar a transacao");
    emTransacao_ = true;
}
void BancoSQLiteBody::confirmarTransacao() {
    QSqlDatabase db = ConexaoBanco::instancia().banco();
    if (!db.commit())
        throw ErroPersistencia("Erro ao confirmar a transacao: " +
                               db.lastError().text().toStdString());
    emTransacao_ = false;
}
void BancoSQLiteBody::desfazerTransacao() {
    if (emTransacao_) {
        ConexaoBanco::instancia().banco().rollback();
        emTransacao_ = false;
    }
    carregar();   // a memoria volta a refletir o que esta gravado
}

// ---- BancoSQLite (handle) ----
BancoSQLite::BancoSQLite() : Banco(), Handle<BancoSQLiteBody>() {}
BancoSQLite::BancoSQLite(const BancoSQLite& o) : Banco(), Handle<BancoSQLiteBody>(o) {}
BancoSQLite& BancoSQLite::operator=(const BancoSQLite& o) {
    Handle<BancoSQLiteBody>::operator=(o);
    return *this;
}
BancoSQLite::~BancoSQLite() {}

Produto* BancoSQLite::buscarProduto(const std::string& codigo) { return pImpl_->buscarProduto(codigo); }
const Produto* BancoSQLite::buscarProduto(const std::string& codigo) const {
    return corpo().buscarProduto(codigo);
}
const Produto& BancoSQLite::adicionarProduto(const DadosProduto& d) { return pImpl_->adicionarProduto(d); }
void BancoSQLite::atualizarProduto(const Produto& p) { pImpl_->atualizarProduto(p); }
int BancoSQLite::quantidadeProdutos() const { return corpo().quantidadeProdutos(); }
const Produto& BancoSQLite::produto(int i) const { return corpo().produto(i); }

const LoteEstoque& BancoSQLite::adicionarLote(int idUnidade, const std::string& codigoProduto,
                                              int quantidade, const Data& dataEntrada,
                                              const Data& validade) {
    return pImpl_->adicionarLote(idUnidade, codigoProduto, quantidade, dataEntrada, validade);
}
void BancoSQLite::atualizarLote(const LoteEstoque& l) { pImpl_->atualizarLote(l); }
int BancoSQLite::quantidadeLotes() const { return corpo().quantidadeLotes(); }
LoteEstoque& BancoSQLite::lote(int i) { return pImpl_->lote(i); }
const LoteEstoque& BancoSQLite::lote(int i) const { return corpo().lote(i); }
const LoteEstoque* BancoSQLite::buscarLote(int id) const { return corpo().buscarLote(id); }

const Venda& BancoSQLite::adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                         int quantidade, const Dinheiro& valorTotal,
                                         const Data& data, int idUsuario) {
    return pImpl_->adicionarVenda(idUnidade, codigoProduto, quantidade, valorTotal,
                                  data, idUsuario);
}
int BancoSQLite::quantidadeVendas() const { return corpo().quantidadeVendas(); }
const Venda& BancoSQLite::venda(int i) const { return corpo().venda(i); }

const Usuario& BancoSQLite::adicionarUsuario(const DadosUsuario& d, const std::string& hashSenha) {
    return pImpl_->adicionarUsuario(d, hashSenha);
}
const Usuario* BancoSQLite::buscarUsuarioPorLogin(const std::string& login) const {
    return corpo().buscarUsuarioPorLogin(login);
}
std::string BancoSQLite::hashSenha(int idUsuario) const { return corpo().hashSenha(idUsuario); }
int BancoSQLite::quantidadeUsuarios() const { return corpo().quantidadeUsuarios(); }

void BancoSQLite::iniciarTransacao() { pImpl_->iniciarTransacao(); }
void BancoSQLite::confirmarTransacao() { pImpl_->confirmarTransacao(); }
void BancoSQLite::desfazerTransacao() { pImpl_->desfazerTransacao(); }
