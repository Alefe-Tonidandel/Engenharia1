/**
 * @file main.cpp (testes funcionais)
 * @brief Executavel func_testes: roda os testes funcionais
 */
#include <iostream>
#include <QCoreApplication>
#include "funcional_tests.h"

/**
 * @brief Roda os quatro testes funcionais (para no primeiro assert que falhar)
 * @param argc numero de argumentos (repassado ao Qt)
 * @param argv argumentos (repassados ao Qt)
 * @return 0 se todos passaram
 */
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
