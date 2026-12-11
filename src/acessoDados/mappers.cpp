/**
 * @file mappers.cpp
 * @brief Implementacao dos Data Mappers
 */
#include "mappers.h"
#include "sql_util.h"

// ---------------- MapperProduto ----------------
std::vector<ProdutoImpl> MapperProduto::carregarTodos() const {
    QSqlQuery q = sql::preparar(
        "SELECT codigo, nome, categoria, custo_centavos, preco_centavos, estoque_minimo "
        "FROM produtos ORDER BY rowid");
    sql::executar(q, "Erro ao ler produtos");
    std::vector<ProdutoImpl> produtos;
    while (q.next()) {
        ProdutoImpl p(sql::lerTexto(q.value(0)), sql::lerTexto(q.value(1)),
                      sql::lerTexto(q.value(2)), sql::lerDinheiro(q.value(3)),
                      q.value(5).toInt());
        Dinheiro preco = sql::lerDinheiro(q.value(4));
        if (preco.centavos() > 0) p.setPreco(preco);
        produtos.push_back(p);
    }
    return produtos;
}

void MapperProduto::inserir(const Produto& p) const {
    QSqlQuery q = sql::preparar(
        "INSERT INTO produtos (codigo, nome, categoria, custo_centavos, preco_centavos, "
        "estoque_minimo) VALUES (?, ?, ?, ?, ?, ?)");
    q.addBindValue(sql::texto(p.codigo()));
    q.addBindValue(sql::texto(p.nome()));
    q.addBindValue(sql::texto(p.categoria()));
    q.addBindValue(sql::centavos(p.custo()));
    q.addBindValue(p.temPreco() ? sql::centavos(p.preco()) : 0LL);
    q.addBindValue(p.estoqueMinimo());
    sql::executar(q, "Erro ao gravar produto");
}

void MapperProduto::atualizar(const Produto& p) const {
    QSqlQuery q = sql::preparar("UPDATE produtos SET preco_centavos = ? WHERE codigo = ?");
    q.addBindValue(p.temPreco() ? sql::centavos(p.preco()) : 0LL);
    q.addBindValue(sql::texto(p.codigo()));
    sql::executar(q, "Erro ao atualizar produto");
}

// ---------------- MapperLote ----------------
std::vector<LoteEstoqueImpl> MapperLote::carregarTodos() const {
    QSqlQuery q = sql::preparar(
        "SELECT id, id_unidade, codigo_produto, quantidade_inicial, saldo, data_entrada, "
        "validade FROM lotes ORDER BY id");
    sql::executar(q, "Erro ao ler lotes");
    std::vector<LoteEstoqueImpl> lotes;
    while (q.next())
        lotes.push_back(LoteEstoqueImpl(q.value(0).toInt(), q.value(1).toInt(),
                                        sql::lerTexto(q.value(2)), q.value(3).toInt(),
                                        q.value(4).toInt(), sql::lerData(q.value(5)),
                                        sql::lerData(q.value(6))));
    return lotes;
}

void MapperLote::inserir(const LoteEstoque& l) const {
    QSqlQuery q = sql::preparar(
        "INSERT INTO lotes (id, id_unidade, codigo_produto, quantidade_inicial, saldo, "
        "data_entrada, validade) VALUES (?, ?, ?, ?, ?, ?, ?)");
    q.addBindValue(l.id());
    q.addBindValue(l.idUnidade());
    q.addBindValue(sql::texto(l.codigoProduto()));
    q.addBindValue(l.quantidadeInicial());
    q.addBindValue(l.saldo());
    q.addBindValue(sql::textoData(l.dataEntrada()));
    q.addBindValue(sql::textoData(l.validade()));
    sql::executar(q, "Erro ao gravar lote");
}

void MapperLote::atualizar(const LoteEstoque& l) const {
    QSqlQuery q = sql::preparar("UPDATE lotes SET saldo = ? WHERE id = ?");
    q.addBindValue(l.saldo());
    q.addBindValue(l.id());
    sql::executar(q, "Erro ao atualizar lote");
}

// ---------------- MapperVenda ----------------
std::vector<VendaImpl> MapperVenda::carregarTodos() const {
    QSqlQuery q = sql::preparar(
        "SELECT id, id_unidade, codigo_produto, quantidade, valor_total_centavos, data, "
        "id_usuario FROM vendas ORDER BY id");
    sql::executar(q, "Erro ao ler vendas");
    std::vector<VendaImpl> vendas;
    while (q.next())
        vendas.push_back(VendaImpl(q.value(0).toInt(), q.value(1).toInt(),
                                   sql::lerTexto(q.value(2)), q.value(3).toInt(),
                                   sql::lerDinheiro(q.value(4)), sql::lerData(q.value(5)),
                                   q.value(6).toInt()));
    return vendas;
}

void MapperVenda::inserir(const Venda& v) const {
    QSqlQuery q = sql::preparar(
        "INSERT INTO vendas (id, id_unidade, codigo_produto, quantidade, "
        "valor_total_centavos, data, id_usuario) VALUES (?, ?, ?, ?, ?, ?, ?)");
    q.addBindValue(v.id());
    q.addBindValue(v.idUnidade());
    q.addBindValue(sql::texto(v.codigoProduto()));
    q.addBindValue(v.quantidade());
    q.addBindValue(sql::centavos(v.valorTotal()));
    q.addBindValue(sql::textoData(v.data()));
    q.addBindValue(v.idUsuario());
    sql::executar(q, "Erro ao gravar venda");
}

// ---------------- MapperUsuario ----------------
std::vector<MapperUsuario::Registro> MapperUsuario::carregarTodos() const {
    QSqlQuery q = sql::preparar(
        "SELECT id, nome, perfil, id_unidade, login, hash_senha FROM usuarios ORDER BY id");
    sql::executar(q, "Erro ao ler usuarios");
    std::vector<Registro> usuarios;
    while (q.next()) {
        Registro r = {UsuarioImpl(q.value(0).toInt(), sql::lerTexto(q.value(1)),
                                  static_cast<Perfil>(q.value(2).toInt()), q.value(3).toInt()),
                      sql::lerTexto(q.value(4)), sql::lerTexto(q.value(5))};
        usuarios.push_back(r);
    }
    return usuarios;
}

void MapperUsuario::inserir(const DadosUsuario& d, const std::string& hashSenha) const {
    QSqlQuery q = sql::preparar(
        "INSERT INTO usuarios (id, nome, perfil, id_unidade, login, hash_senha) "
        "VALUES (?, ?, ?, ?, ?, ?)");
    q.addBindValue(d.id);
    q.addBindValue(sql::texto(d.nome));
    q.addBindValue(static_cast<int>(d.perfil));
    q.addBindValue(d.idUnidade);
    q.addBindValue(sql::texto(d.login));
    q.addBindValue(sql::texto(hashSenha));
    sql::executar(q, "Erro ao gravar usuario");
}
