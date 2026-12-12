/**
 * @file funcional_tests.h
 * @brief Testes funcionais: um por cenario da secao 4 do Sprint 2
 */
#ifndef FUNCIONAL_TESTS_H
#define FUNCIONAL_TESTS_H

/// Gestor da Rede: catalogo e preco padrao (familia em memoria)
void cadastroFuncionalTest();
/// Repositor de Estoque: entrada de lotes (familia em memoria)
void entradaFuncionalTest();
/// Operador de Caixa: venda pelo lote que vence primeiro (familia em memoria)
void vendaFuncionalTest();
/// Os fluxos acima sobre o SQLite, com a fabrica SQLite
void sqliteFuncionalTest();

#endif
