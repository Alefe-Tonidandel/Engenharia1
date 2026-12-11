/**
 * @file regras_aplicacao.h
 * @brief Escolha, em tempo de compilacao, das regras de negocio da aplicacao
 * @details Ponto de customizacao da inversao de controle: os servicos da
 *          logica sao templates (ServicoCadastrosGenerico,
 *          ServicoEstoqueGenerico) e a aplicacao decide aqui com quais regras
 *          eles sao compilados. A fabrica usa RegrasAplicacao para criar os
 *          servicos.
 *
 *          A rede usa as regras do Sprint 2 (RegrasPadrao), que ja estao
 *          compiladas dentro de logicaNegocio.dll. Para mudar uma regra basta
 *          trocar o typedef, por exemplo:
 *          @code
 *          typedef RegrasSaidaFIFO RegrasAplicacao;   // baixa por ordem de entrada
 *          @endcode
 *          ou definir uma struct derivada de RegrasPadrao.
 */
#ifndef REGRAS_APLICACAO_H
#define REGRAS_APLICACAO_H

#include "regras_negocio.h"

/// Regras de negocio usadas pela aplicacao Bom-Preco
typedef RegrasPadrao RegrasAplicacao;

#endif
