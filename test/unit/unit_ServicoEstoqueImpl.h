/**
 * @file unit_ServicoEstoqueImpl.h
 * @brief Testes unitarios da classe ServicoEstoqueImpl
 */
#ifndef UNIT_SERVICOESTOQUEIMPL_H
#define UNIT_SERVICOESTOQUEIMPL_H

void unit_ServicoEstoqueImpl_construtor(void);
void unit_ServicoEstoqueImpl_copyConstrutor(void);
void unit_ServicoEstoqueImpl_operatorAtribuicao(void);
void unit_ServicoEstoqueImpl_destrutor(void);
void unit_ServicoEstoqueImpl_registrarEntrada(void);
void unit_ServicoEstoqueImpl_registrarVenda(void);
void unit_ServicoEstoqueImpl_consultarEstoque(void);
void unit_ServicoEstoqueImpl_consultarIndicadores(void);
void unit_ServicoEstoqueImpl_podeVerIndicadores(void);
void run_unit_tests_ServicoEstoqueImpl(void);

#endif
