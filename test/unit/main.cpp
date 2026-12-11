#include <iostream>
#include <QCoreApplication>
#include "unit_tests.h"
#include "unit_UsuarioImpl.h"
#include "unit_SessaoImpl.h"
#include "unit_ProdutoImpl.h"
#include "unit_LoteEstoqueImpl.h"
#include "unit_VendaImpl.h"
#include "unit_BancoImpl.h"
#include "unit_ServicoCadastrosImpl.h"
#include "unit_ServicoEstoqueImpl.h"
#include "unit_Dinheiro.h"
#include "unit_Data.h"
#include "unit_Relogio.h"
#include "unit_ItemEstoque.h"
#include "unit_Resultado.h"
#include "unit_FabricaMemoria.h"
#include "unit_HandleBody.h"
#include "unit_RegrasEstoque.h"
#include "unit_ConexaoBanco.h"
#include "unit_BancoSQLite.h"
#include "unit_Catalogo.h"
#include "unit_Regras.h"
#include "unit_ServicoAutenticacao.h"
#include "unit_FabricaSQLite.h"

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);   // o Qt Sql carrega o driver SQLite como plugin
    std::cout << "Testes unitarios\n";
    run_unit_tests_globais();
    run_unit_tests_UsuarioImpl();
    run_unit_tests_SessaoImpl();
    run_unit_tests_ProdutoImpl();
    run_unit_tests_LoteEstoqueImpl();
    run_unit_tests_VendaImpl();
    run_unit_tests_BancoImpl();
    run_unit_tests_ServicoCadastrosImpl();
    run_unit_tests_ServicoEstoqueImpl();
    run_unit_tests_RegrasEstoque();
    run_unit_tests_Dinheiro();
    run_unit_tests_Data();
    run_unit_tests_Relogio();
    run_unit_tests_ItemEstoque();
    run_unit_tests_Resultado();
    run_unit_tests_FabricaMemoria();
    run_unit_tests_HandleBody();
    run_unit_tests_Regras();
    run_unit_tests_Catalogo();
    run_unit_tests_ServicoAutenticacao();
    run_unit_tests_ConexaoBanco();
    run_unit_tests_BancoSQLite();
    run_unit_tests_FabricaSQLite();
    std::cout << "Todos os testes unitarios passaram.\n";
    return 0;
}