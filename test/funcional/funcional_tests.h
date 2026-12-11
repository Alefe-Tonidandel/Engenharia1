#ifndef FUNCIONAL_TESTS_H
#define FUNCIONAL_TESTS_H

// Cada funcao e um dos tres cenarios da secao 4 do Sprint 2
void cadastroFuncionalTest();   // Gestor da Rede: catalogo e preco padrao
void entradaFuncionalTest();    // Repositor de Estoque: entrada de lotes
void vendaFuncionalTest();      // Operador de Caixa: venda pelo lote que vence primeiro

void sqliteFuncionalTest();    // os fluxos acima sobre o SQLite, criados pela fabrica

#endif
