/**
 * @file servico_cadastros_impl.cpp
 * @brief Instanciacao explicita do servico de cadastros com RegrasPadrao
 * @details O codigo do template esta em servico_cadastros_impl.h. Aqui ele e
 *          compilado (e exportado) para as regras padrao, entao a regra de
 *          negocio continua dentro de logicaNegocio.dll. A exportacao
 *          (LOGICA_API) vem da declaracao extern template do header.
 */
#include "servico_cadastros_impl.h"

template class ServicoCadastrosBody<RegrasPadrao>;
template class ServicoCadastrosGenerico<RegrasPadrao>;
