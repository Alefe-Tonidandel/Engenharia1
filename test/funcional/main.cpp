#ifndef MAIN_FUNCIONAL_TESTS
#define MAIN_FUNCIONAL_TESTS
#include <iostream>
#include <QCoreApplication>
#include "funcional_tests.h"
#include "banco.h"
#include "servico_cadastros.h"
#include "servico_estoque.h"

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);   // o Qt Sql carrega o driver SQLite como plugin
    std::cout << "Testes funcionais\n";
    cadastroFuncionalTest();
    entradaFuncionalTest();
    vendaFuncionalTest();
    sqliteFuncionalTest();
    std::cout << "Todos os testes funcionais passaram.\n";
    return 0;
}
#endif
