/**
 * @file dados_iniciais.h
 * @brief Carga inicial de um banco vazio (usuarios e dados de demonstracao)
 */
#ifndef DADOS_INICIAIS_H
#define DADOS_INICIAIS_H

#include "fabrica.h"

/**
 * @brief Preenche um banco sem usuarios com os dados do Sprint 2
 * @details Cadastra os usuarios (senha "1234"; o administrador usa "admin"),
 *          os produtos e precos da Tabela 3 e lotes como os da Tabela 4,
 *          com validades contadas a partir de hoje. Produtos e lotes passam
 *          pelos servicos, entao as regras de negocio sao respeitadas.
 *          Nao faz nada se o banco ja tiver usuarios.
 * @param fabrica fabrica usada para criar sessoes e servicos
 * @param banco   banco a preencher
 * @return true se a carga foi feita
 */
bool popularDadosIniciais(Fabrica& fabrica, Banco& banco);

#endif
