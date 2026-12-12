/**
 * @file criadores_servicos.h
 * @brief Factory Methods dos servicos, ja com as regras da aplicacao
 * @details As regras de negocio (RegrasAplicacao) sao escolhidas pela aplicacao,
 *          entao os servicos sao criados aqui, no executavel. Quem chama (as
 *          fabricas) so ve as interfaces ServicoCadastros e ServicoEstoque.
 */
#ifndef CRIADORES_SERVICOS_H
#define CRIADORES_SERVICOS_H

#include "servico_cadastros.h"
#include "servico_estoque.h"
#include "sessao.h"
#include "banco.h"

/**
 * @brief Cria o servico de cadastros ligado a uma sessao e a um banco
 * @param sessao usuario logado (deve existir enquanto o servico existir)
 * @param banco banco usado (deve existir enquanto o servico existir)
 * @return novo ServicoCadastros (apagar com delete)
 */
ServicoCadastros* novoServicoCadastros(const Sessao& sessao, Banco& banco);

/**
 * @brief Cria o servico de estoque ligado a uma sessao e a um banco
 * @param sessao usuario logado (deve existir enquanto o servico existir)
 * @param banco banco usado (deve existir enquanto o servico existir)
 * @return novo ServicoEstoque (apagar com delete)
 */
ServicoEstoque* novoServicoEstoque(const Sessao& sessao, Banco& banco);

#endif
