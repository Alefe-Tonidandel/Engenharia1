/**
 * @file unit_Catalogo.cpp
 * @brief Testes unitarios do Composite do catalogo
 */
#include <cassert>
#include <memory>
#include <stdexcept>
#include "unit_Catalogo.h"
#include "catalogo_impl.h"
#include "banco_impl.h"
#include "sessao_impl.h"
#include "servico_estoque_impl.h"

namespace {
std::unique_ptr<ComponenteCatalogo> item(const char* nome, int valida, int vencida,
                                         int minimo, double custo) {
    ItemEstoque e("X", nome, valida, vencida, minimo, valida > 0, Data(2026, 11, 5));
    return std::unique_ptr<ComponenteCatalogo>(new ItemCatalogo(e, Dinheiro::reais(custo)));
}
}

void unit_Catalogo_folha(void){
    std::unique_ptr<ComponenteCatalogo> f = item("Tomate", 10, 3, 20, 8.40);
    assert(!f->ehCategoria() && f->nome() == "Tomate");
    assert(f->quantidadeValida() == 10 && f->quantidadeVencida() == 3);
    assert(f->valorEmEstoque() == Dinheiro::reais(84.00));      // so a parte valida
    assert(f->produtosAbaixoDoMinimo() == 1 && f->quantidadeFilhos() == 0);
    bool lancou = false;
    try { f->filho(0); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
}

void unit_Catalogo_composto(void){
    CategoriaCatalogo raiz("Unidade 1");
    raiz.subcategoria("Hortifruti").adicionar(item("Tomate", 10, 3, 20, 8.40));
    CategoriaCatalogo& graos = raiz.subcategoria("Mercearia").subcategoria("Graos");
    graos.adicionar(item("Arroz", 100, 0, 40, 22.00));
    graos.adicionar(item("Feijao", 0, 5, 30, 6.80));

    // o cliente trata categoria e produto pela mesma interface
    const ComponenteCatalogo& c = raiz;
    assert(c.ehCategoria() && c.quantidadeFilhos() == 2);
    assert(c.quantidadeValida() == 110 && c.quantidadeVencida() == 8);
    assert(c.valorEmEstoque() == Dinheiro::reais(84.00 + 2200.00));
    assert(c.produtosAbaixoDoMinimo() == 2);                    // tomate e feijao
    const ComponenteCatalogo& mercearia = c.filho(1);
    assert(mercearia.nome() == "Mercearia" && mercearia.filho(0).nome() == "Graos");
    assert(mercearia.quantidadeValida() == 100);
    bool lancou = false;
    try { c.filho(5); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
}

void unit_Catalogo_subcategoria(void){
    CategoriaCatalogo raiz("raiz");
    CategoriaCatalogo& a = raiz.subcategoria("Mercearia");
    CategoriaCatalogo& b = raiz.subcategoria("Mercearia");
    assert(&a == &b && raiz.quantidadeFilhos() == 1);
    CategoriaCatalogo vazia("vazia");
    assert(vazia.quantidadeValida() == 0 && vazia.valorEmEstoque() == Dinheiro());
}

void unit_Catalogo_consultarCatalogo(void){
    BancoImpl banco;
    DadosProduto produtos[] = {
        {"BP-1265", "Tomate", "Hortifruti",      Dinheiro::reais(8.40),  20},
        {"BP-0501", "Arroz",  "Mercearia/Graos", Dinheiro::reais(22.00), 40},
        {"BP-0999", "Feijao", "Mercearia/Graos", Dinheiro::reais(6.80),  30}};
    for (const DadosProduto& d : produtos) banco.adicionarProduto(d);
    banco.adicionarLote(1, "BP-1265", 30, Data(2026, 10, 26), Data(2026, 10, 30));
    banco.adicionarLote(1, "BP-0501", 100, Data(2026, 10, 26), Data(2027, 3, 1));
    banco.adicionarLote(2, "BP-0501", 7, Data(2026, 10, 26), Data(2027, 3, 1));   // outra unidade
    Relogio::fixar(Data(2026, 10, 28));

    SessaoImpl gerente(UsuarioImpl(41, "Fernanda Alves", Perfil::GerenteUnidade, 1));
    ServicoEstoqueImpl estoque(gerente, banco);
    Resultado<std::shared_ptr<const ComponenteCatalogo> > r = estoque.consultarCatalogo(FiltroEstoque());
    assert(r.ok());
    const ComponenteCatalogo& raiz = *r.valor;
    assert(raiz.nome() == "Unidade 1" && raiz.quantidadeFilhos() == 2);
    assert(raiz.quantidadeValida() == 130);                     // 30 tomate + 100 arroz
    const ComponenteCatalogo& graos = raiz.filho(1).filho(0);
    assert(graos.nome() == "Graos" && graos.quantidadeFilhos() == 2);
    assert(graos.valorEmEstoque() == Dinheiro::reais(2200.00));

    SessaoImpl op(UsuarioImpl(31, "Pedro Alves", Perfil::OperadorCaixa, 1));
    ServicoEstoqueImpl caixa(op, banco);
    assert(caixa.consultarCatalogo(FiltroEstoque()).erro == Erro::AcessoNegado);
}

void unit_Catalogo_codigo(void){
    ItemEstoque e("BP-1265", "Tomate", 10, 0, 20, true, Data(2026, 11, 5));
    ItemCatalogo folha(e, Dinheiro::reais(8.40));
    assert(folha.codigo() == "BP-1265");              // o repositor ve o codigo
    CategoriaCatalogo cat("Hortifruti");
    assert(cat.codigo().empty());                       // categoria nao tem codigo
}

void run_unit_tests_Catalogo(void){
    unit_Catalogo_codigo();
    unit_Catalogo_folha();
    unit_Catalogo_composto();
    unit_Catalogo_subcategoria();
    unit_Catalogo_consultarCatalogo();
}
