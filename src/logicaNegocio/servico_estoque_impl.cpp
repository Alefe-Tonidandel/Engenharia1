/**
 * @file servico_estoque_impl.cpp
 * @brief Instanciacao explicita do servico de estoque com RegrasPadrao
 * @details O codigo do template esta em servico_estoque_impl.h. Aqui ele e
 *          compilado (e exportado) para as regras padrao, entao a regra de
 *          negocio continua dentro de logicaNegocio.dll. A exportacao
 *          (LOGICA_API) vem da declaracao extern template do header.
 */
#include "servico_estoque_impl.h"

template class ServicoEstoqueBody<RegrasPadrao>;
template class ServicoEstoqueGenerico<RegrasPadrao>;
