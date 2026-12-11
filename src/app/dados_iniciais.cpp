/**
 * @file dados_iniciais.cpp
 * @brief Implementacao da carga inicial
 */
#include "dados_iniciais.h"
#include <memory>
#include <QDate>
#include "data.h"
#include "dinheiro.h"

namespace {
/// Data de hoje (Relogio da logica) somada de n dias
Data daquiA(int dias) {
    Data hoje = Relogio::hoje();
    QDate d = QDate(hoje.ano(), hoje.mes(), hoje.dia()).addDays(dias);
    return Data(d.year(), d.month(), d.day());
}
}

bool popularDadosIniciais(Fabrica& fabrica, Banco& banco) {
    if (banco.quantidadeUsuarios() > 0) return false;

    DadosUsuario usuarios[] = {
        {1,  "Administrador",  Perfil::Administrador,    0},
        {10, "Rafael Lima",    Perfil::GestorRede,       0},
        {21, "Joana Reis",     Perfil::RepositorEstoque, 1},
        {31, "Pedro Alves",    Perfil::OperadorCaixa,    1},
        {41, "Fernanda Alves", Perfil::GerenteUnidade,   1}};
    for (const DadosUsuario& u : usuarios) banco.adicionarUsuario(u);

    std::unique_ptr<Sessao> gestor(fabrica.criarSessao(*banco.buscarUsuario(10)));
    std::unique_ptr<ServicoCadastros> cadastros(fabrica.criarServicoCadastros(*gestor, banco));
    DadosProduto produtos[] = {
        {"BP-1265", "Tomate italiano (kg)", "Hortifruti",       Dinheiro::reais(8.40),  20},
        {"BP-0501", "Arroz branco 5 kg",    "Mercearia/Graos",  Dinheiro::reais(22.00), 40},
        {"BP-0999", "Feijao preto 1 kg",    "Mercearia/Graos",  Dinheiro::reais(6.80),  30},
        {"BP-0720", "Leite integral 1 L",   "Laticinios",       Dinheiro::reais(3.60),  60}};
    for (const DadosProduto& d : produtos) cadastros->cadastrarProduto(d);
    cadastros->definirPrecoPadrao("BP-1265", Dinheiro::reais(11.20));
    cadastros->definirPrecoPadrao("BP-0501", Dinheiro::reais(26.90));
    cadastros->definirPrecoPadrao("BP-0720", Dinheiro::reais(4.49));   // BP-0999 fica sem preco

    std::unique_ptr<Sessao> repo(fabrica.criarSessao(*banco.buscarUsuario(21)));
    std::unique_ptr<ServicoEstoque> estoque(fabrica.criarServicoEstoque(*repo, banco));
    estoque->registrarEntrada("BP-1265", 30, daquiA(4));
    estoque->registrarEntrada("BP-1265", 50, daquiA(10));
    estoque->registrarEntrada("BP-0501", 100, daquiA(120));
    estoque->registrarEntrada("BP-0720", 40, daquiA(50));
    return true;
}
