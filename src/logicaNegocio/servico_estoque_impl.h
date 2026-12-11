/**
 * @file servico_estoque_impl.h
 * @brief Declaracao de ServicoEstoqueBody (corpo) e ServicoEstoqueImpl (handle)
 */
#ifndef SERVICO_ESTOQUE_IMPL_H
#define SERVICO_ESTOQUE_IMPL_H

#include "sessao.h"
#include "banco.h"
#include "servico_estoque.h"
#include "handle_body.h"

/**
 * @brief Corpo do servico de estoque: regras de entrada, venda e consulta
 * @details Guarda ponteiros NAO-proprietarios para a Sessao e o Banco.
 */
class LOGICA_API ServicoEstoqueBody : public Body {
public:
    ServicoEstoqueBody();
    ServicoEstoqueBody(const Sessao& sessao, Banco& banco);
    ~ServicoEstoqueBody();

    Resultado<const LoteEstoque*> registrarEntrada(const std::string& codigo, int quantidade, const Data& validade);
    Resultado<const Venda*> registrarVenda(const std::string& codigo, int quantidade);
    Resultado<std::vector<ItemEstoque> > consultarEstoque(const FiltroEstoque& filtro);

private:
    const Sessao* sessao_;
    Banco*        banco_;
};

/**
 * @brief Implementacao concreta de ServicoEstoque (handle de ServicoEstoqueBody)
 * 
 */
class LOGICA_API ServicoEstoqueImpl : public ServicoEstoque, public Handle<ServicoEstoqueBody> {
public:
    ServicoEstoqueImpl();
    ServicoEstoqueImpl(const Sessao& sessao, Banco& banco);
    ServicoEstoqueImpl(const ServicoEstoqueImpl& o);
    ServicoEstoqueImpl& operator=(const ServicoEstoqueImpl& o);
    ~ServicoEstoqueImpl();


    Resultado<const LoteEstoque*> registrarEntrada(const std::string& codigo, int quantidade, const Data& validade) override;
    Resultado<const Venda*> registrarVenda(const std::string& codigo, int quantidade) override;
    Resultado<std::vector<ItemEstoque> > consultarEstoque(const FiltroEstoque& filtro) override;
};

#endif
