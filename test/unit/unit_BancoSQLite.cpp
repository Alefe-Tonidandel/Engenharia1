/**
 * @file unit_BancoSQLite.cpp
 * @brief Testes unitarios de BancoSQLite (Data Mapper + identity map + transacao)
 */
#include <cassert>
#include <string>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include "unit_BancoSQLite.h"
#include "banco_sqlite.h"
#include "conexao_banco.h"
#include "sessao_impl.h"
#include "servico_cadastros_impl.h"
#include "servico_estoque_impl.h"

namespace {
/// arquivo temporario exclusivo deste processo
std::string arquivoTemporario() {
    QString nome = QString("bompreco_teste_%1.db").arg(QCoreApplication::applicationPid());
    return QDir::temp().filePath(nome).toStdString();
}
DadosProduto tomate() {
    DadosProduto d = {"BP-1265", "Tomate italiano (kg)", "Hortifruti", Dinheiro::reais(8.40), 20};
    return d;
}
}

void unit_BancoSQLite_semConexao(void){
    ConexaoBanco::instancia().fechar();
    bool lancou = false;
    try { BancoSQLite b; } catch (const ErroPersistencia&) { lancou = true; }
    assert(lancou);
}

void unit_BancoSQLite_persistencia(void){
    const std::string arquivo = arquivoTemporario();
    QFile::remove(QString::fromStdString(arquivo));
    ConexaoBanco::instancia().abrir(arquivo);
    {
        BancoSQLite banco;
        banco.adicionarProduto(tomate());
        Produto* p = banco.buscarProduto("BP-1265");
        p->setPreco(Dinheiro::reais(11.20));
        banco.atualizarProduto(*p);
        banco.adicionarLote(1, "BP-1265", 30, Data(2026, 10, 26), Data(2026, 10, 30));
        banco.adicionarLote(1, "BP-1265", 50, Data(2026, 10, 26), Data(2026, 11, 5));
        banco.lote(1).baixar(8);
        banco.atualizarLote(banco.lote(1));
        banco.adicionarVenda(1, "BP-1265", 8, Dinheiro::reais(89.60), Data(2026, 10, 28), 31);
        DadosUsuario u = {31, "Pedro Alves", Perfil::OperadorCaixa, 1, "pedro"};
        banco.adicionarUsuario(u, "hash-do-pedro");
    }
    ConexaoBanco::instancia().fechar();

    ConexaoBanco::instancia().abrir(arquivo);                   // "outra execucao"
    {
        BancoSQLite banco;
        assert(banco.quantidadeProdutos() == 1);
        const Produto* p = banco.buscarProduto("BP-1265");
        assert(p && p->nome() == "Tomate italiano (kg)" && p->categoria() == "Hortifruti");
        assert(p->custo() == Dinheiro::reais(8.40) && p->preco() == Dinheiro::reais(11.20));
        assert(p->estoqueMinimo() == 20);

        assert(banco.quantidadeLotes() == 2);
        assert(banco.buscarLote(1)->saldo() == 30);
        assert(banco.buscarLote(2)->saldo() == 42 && banco.buscarLote(2)->quantidadeInicial() == 50);
        assert(banco.buscarLote(2)->validade() == Data(2026, 11, 5));
        assert(banco.buscarLote(2)->dataEntrada() == Data(2026, 10, 26));

        assert(banco.quantidadeVendas() == 1);
        assert(banco.venda(0).valorTotal() == Dinheiro::reais(89.60));
        assert(banco.venda(0).data() == Data(2026, 10, 28) && banco.venda(0).idUsuario() == 31);

        const Usuario* u = banco.buscarUsuarioPorLogin("pedro");
        assert(u && u->id() == 31 && u->perfil() == Perfil::OperadorCaixa && u->idUnidade() == 1);
        assert(banco.hashSenha(31) == "hash-do-pedro");

        // os ids continuam de onde pararam
        assert(banco.adicionarLote(1, "BP-1265", 5, Data(2026, 10, 29), Data(2026, 12, 1)).id() == 3);
    }
    ConexaoBanco::instancia().fechar();
    QFile::remove(QString::fromStdString(arquivo));
}

void unit_BancoSQLite_identityMap(void){
    ConexaoBanco::instancia().abrir(":memory:");
    {
        BancoSQLite banco;
        const Produto& p = banco.adicionarProduto(tomate());
        assert(&p == banco.buscarProduto("BP-1265"));           // um objeto por linha
        assert(&banco.produto(0) == &p);
        const LoteEstoque& l = banco.adicionarLote(1, "BP-1265", 30, Data(2026, 10, 26),
                                                   Data(2026, 10, 30));
        assert(&l == banco.buscarLote(1) && &l == &banco.lote(0));
        BancoSQLite copia(banco);                               // handle/body
        assert(copia.refCount() == 2 && copia.buscarProduto("BP-1265") == &p);
    }
    ConexaoBanco::instancia().fechar();
}

void unit_BancoSQLite_erroDeGravacao(void){
    ConexaoBanco::instancia().abrir(":memory:");
    {
        BancoSQLite banco;
        banco.adicionarProduto(tomate());
        bool lancou = false;
        try { banco.adicionarProduto(tomate()); }               // PRIMARY KEY repetida
        catch (const ErroPersistencia&) { lancou = true; }
        assert(lancou && banco.quantidadeProdutos() == 1);      // a memoria nao mudou

        lancou = false;
        try { banco.adicionarLote(1, "BP-0000", 5, Data(2026, 10, 26), Data(2026, 11, 1)); }
        catch (const ErroPersistencia&) { lancou = true; }      // FOREIGN KEY: produto nao existe
        assert(lancou && banco.quantidadeLotes() == 0);
    }
    ConexaoBanco::instancia().fechar();
}

void unit_BancoSQLite_transacao(void){
    ConexaoBanco::instancia().abrir(":memory:");
    {
        BancoSQLite banco;
        banco.adicionarProduto(tomate());
        banco.adicionarLote(1, "BP-1265", 30, Data(2026, 10, 26), Data(2026, 10, 30));

        banco.iniciarTransacao();
        banco.lote(0).baixar(10);
        banco.atualizarLote(banco.lote(0));
        banco.adicionarVenda(1, "BP-1265", 10, Dinheiro::reais(112.00), Data(2026, 10, 28), 31);
        banco.desfazerTransacao();                              // nada disso vale
        assert(banco.quantidadeVendas() == 0);
        assert(banco.buscarLote(1)->saldo() == 30);

        banco.iniciarTransacao();
        banco.lote(0).baixar(10);
        banco.atualizarLote(banco.lote(0));
        banco.confirmarTransacao();
        banco.desfazerTransacao();                              // sem transacao: so recarrega
        assert(banco.buscarLote(1)->saldo() == 20);
    }
    ConexaoBanco::instancia().fechar();
}

void unit_BancoSQLite_servicos(void){
    ConexaoBanco::instancia().abrir(":memory:");
    {
        BancoSQLite banco;
        SessaoImpl gestor(UsuarioImpl(10, "Rafael Lima", Perfil::GestorRede, 0));
        ServicoCadastrosImpl cad(gestor, banco);
        assert(cad.cadastrarProduto(tomate()).ok());
        assert(cad.cadastrarProduto(tomate()).erro == Erro::Duplicado);
        assert(cad.definirPrecoPadrao("BP-1265", Dinheiro::reais(11.20)).ok());

        Relogio::fixar(Data(2026, 10, 26));
        SessaoImpl repo(UsuarioImpl(21, "Joana Reis", Perfil::RepositorEstoque, 1));
        ServicoEstoqueImpl estoque(repo, banco);
        assert(estoque.registrarEntrada("BP-1265", 30, Data(2026, 10, 30)).ok());
        assert(estoque.registrarEntrada("BP-1265", 50, Data(2026, 11, 5)).ok());

        Relogio::fixar(Data(2026, 10, 28));
        SessaoImpl op(UsuarioImpl(31, "Pedro Alves", Perfil::OperadorCaixa, 1));
        ServicoEstoqueImpl caixa(op, banco);
        Resultado<const Venda*> v = caixa.registrarVenda("BP-1265", 35);   // 30 do lote 1 + 5 do 2
        assert(v.ok() && v.valor->valorTotal() == Dinheiro::reais(392.00));

        // o que foi gravado no SQLite (relido do arquivo, nao da memoria)
        BancoSQLite relido;
        assert(relido.buscarLote(1)->saldo() == 0 && relido.buscarLote(2)->saldo() == 45);
        assert(relido.quantidadeVendas() == 1 && relido.buscarProduto("BP-1265")->temPreco());
    }
    ConexaoBanco::instancia().fechar();
}

void run_unit_tests_BancoSQLite(void){
    unit_BancoSQLite_semConexao();
    unit_BancoSQLite_persistencia();
    unit_BancoSQLite_identityMap();
    unit_BancoSQLite_erroDeGravacao();
    unit_BancoSQLite_transacao();
    unit_BancoSQLite_servicos();
}
