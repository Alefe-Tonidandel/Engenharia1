/**
 * @file unit_Regras.cpp
 * @brief Testes da inversao de controle em tempo de compilacao
 * @details Os mesmos servicos (templates) sao compilados com classes de regras
 *          diferentes, e o comportamento muda sem alterar o codigo do servico.
 */
#include <cassert>
#include "unit_Regras.h"
#include "regras_negocio.h"
#include "banco_impl.h"
#include "sessao_impl.h"
#include "servico_cadastros_impl.h"
#include "servico_estoque_impl.h"

namespace {
/// Regras de um "cliente" diferente: so o administrador mexe no catalogo
struct RegrasSoAdministrador : RegrasPadrao {
    static bool podeGerirCatalogo(Perfil p) { return p == Perfil::Administrador; }
};

/// Banco com o tomate e dois lotes: o 1 entrou antes mas vence depois
void montar(BancoImpl& banco) {
    DadosProduto d = {"BP-1265", "Tomate", "Hortifruti", Dinheiro::reais(8.40), 20};
    banco.adicionarProduto(d);
    banco.buscarProduto("BP-1265")->setPreco(Dinheiro::reais(11.20));
    banco.adicionarLote(1, "BP-1265", 30, Data(2026, 10, 20), Data(2026, 11, 30));  // lote 1
    banco.adicionarLote(1, "BP-1265", 30, Data(2026, 10, 25), Data(2026, 11, 5));   // lote 2
    Relogio::fixar(Data(2026, 10, 28));
}
}

void unit_Regras_padrao(void){
    assert(RegrasPadrao::podeGerirCatalogo(Perfil::GestorRede));
    assert(!RegrasPadrao::podeGerirCatalogo(Perfil::OperadorCaixa));
    assert(RegrasPadrao::podeRegistrarVenda(Perfil::GerenteUnidade));
    assert(!RegrasPadrao::podeRegistrarVenda(Perfil::RepositorEstoque));
    assert(RegrasPadrao::consultaQualquerUnidade(Perfil::Administrador));
    assert(RegrasSaidaFIFO::podeGerirCatalogo(Perfil::GestorRede));   // herdada
    assert(RegrasPadrao::podeVerIndicadores(Perfil::GerenteUnidade));
    assert(RegrasPadrao::podeVerIndicadores(Perfil::GestorRede));
    assert(!RegrasPadrao::podeVerIndicadores(Perfil::RepositorEstoque));
    assert(!RegrasPadrao::podeVerIndicadores(Perfil::OperadorCaixa));

    // padrao (FEFO): baixa primeiro do lote 2, que vence antes
    BancoImpl banco;
    montar(banco);
    SessaoImpl op(UsuarioImpl(31, "Pedro Alves", Perfil::OperadorCaixa, 1));
    ServicoEstoqueImpl caixa(op, banco);
    assert(caixa.registrarVenda("BP-1265", 10).ok());
    assert(banco.buscarLote(1)->saldo() == 30 && banco.buscarLote(2)->saldo() == 20);
}

void unit_Regras_saidaFIFO(void){
    // FIFO: o mesmo servico, compilado com outra regra, baixa do lote 1
    BancoImpl banco;
    montar(banco);
    SessaoImpl op(UsuarioImpl(31, "Pedro Alves", Perfil::OperadorCaixa, 1));
    ServicoEstoqueGenerico<RegrasSaidaFIFO> caixa(op, banco);
    assert(caixa.registrarVenda("BP-1265", 10).ok());
    assert(banco.buscarLote(1)->saldo() == 20 && banco.buscarLote(2)->saldo() == 30);
}

void unit_Regras_acessoCustomizado(void){
    BancoImpl banco;
    DadosProduto d = {"BP-0501", "Arroz", "Mercearia", Dinheiro::reais(22.00), 40};
    SessaoImpl gestor(UsuarioImpl(10, "Rafael Lima", Perfil::GestorRede, 0));
    SessaoImpl admin(UsuarioImpl(1, "Administrador", Perfil::Administrador, 0));

    ServicoCadastrosGenerico<RegrasSoAdministrador> cadGestor(gestor, banco);
    assert(cadGestor.cadastrarProduto(d).erro == Erro::AcessoNegado);   // no padrao seria ok
    ServicoCadastrosGenerico<RegrasSoAdministrador> cadAdmin(admin, banco);
    assert(cadAdmin.cadastrarProduto(d).ok());
}

void run_unit_tests_Regras(void){
    unit_Regras_padrao();
    unit_Regras_saidaFIFO();
    unit_Regras_acessoCustomizado();
}
