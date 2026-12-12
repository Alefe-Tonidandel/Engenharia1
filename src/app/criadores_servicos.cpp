/**
 * @file criadores_servicos.cpp
 * @brief Implementacao dos Factory Methods dos servicos (com RegrasAplicacao)
 */
#include "criadores_servicos.h"
#include "servico_cadastros_impl.h"
#include "servico_estoque_impl.h"
#include "regras_aplicacao.h"

ServicoCadastros* novoServicoCadastros(const Sessao& sessao, Banco& banco) {
    return new ServicoCadastrosGenerico<RegrasAplicacao>(sessao, banco);
}

ServicoEstoque* novoServicoEstoque(const Sessao& sessao, Banco& banco) {
    return new ServicoEstoqueGenerico<RegrasAplicacao>(sessao, banco);
}
