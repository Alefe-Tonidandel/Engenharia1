#ifndef MAIN_FUNCIONAL_TESTS
#define MAIN_FUNCIONAL_TESTS
#include <iostream>
#include "funcional_tests.h"
#include "banco.h"
#include "servico_cadastros.h"
#include "servico_estoque.h"

int main() {
    std::cout << "Testes funcionais\n";
    cadastroFuncionalTest();
    entradaFuncionalTest();
    vendaFuncionalTest();
    std::cout << "Todos os testes funcionais passaram.\n";
    return 0;
}
#endif
