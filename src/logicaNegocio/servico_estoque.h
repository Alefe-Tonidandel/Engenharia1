/**
 * @file servico_estoque.h
 * @brief Interface ServicoEstoque
 */
#ifndef SERVICO_ESTOQUE_H
#define SERVICO_ESTOQUE_H

#include <memory>
#include <string>
#include <vector>
#include "tipos.h"
#include "item_estoque.h"
#include "filtro_estoque.h"
#include "componente_catalogo.h"
#include "lote.h"
#include "venda.h"
#include "indicadores.h"

/**
 * @brief Servico de estoque
 * @details Registra entradas de lotes e vendas, sempre na unidade do usuario
 *          da sessao, e consulta o estoque.
 */
class ServicoEstoque {
public:
    virtual ~ServicoEstoque() {} ///< destrutor virtual

    /**
     * @brief Registra a entrada de um lote na unidade do usuario da sessao
     * @param codigo     codigo do produto
     * @param quantidade quantidade recebida (> 0)
     * @param validade   validade do lote (nao pode ter passado)
     * @return o lote criado, ou o erro
     */
    virtual Resultado<const LoteEstoque*> registrarEntrada(const std::string& codigo, int quantidade, const Data& validade) = 0;

    /**
     * @brief Registra uma venda, baixando dos lotes validos na ordem das regras
     * @param codigo     codigo do produto
     * @param quantidade quantidade vendida (> 0)
     * @return a venda criada, ou o erro (nada e baixado em caso de erro)
     */
    virtual Resultado<const Venda*> registrarVenda(const std::string& codigo, int quantidade) = 0;

    /**
     * @brief Situacao do estoque de cada produto numa unidade
     * @param filtro unidade (obrigatoria para gestor/admin) e categoria
     * @return uma linha por produto, ou o erro
     */
    virtual Resultado<std::vector<ItemEstoque> > consultarEstoque(const FiltroEstoque& filtro) = 0;

    /**
     * @brief Mesma consulta, organizada em arvore de categorias (Composite)
     * @details Categorias com "/" viram subcategorias (ex.: "Mercearia/Graos").
     *          A raiz e a unidade consultada.
     * @param filtro unidade e categoria, como em consultarEstoque
     * @return a raiz da arvore, ou o erro
     */
    virtual Resultado<std::shared_ptr<const ComponenteCatalogo> > consultarCatalogo(const FiltroEstoque& filtro) = 0;

    /// @return true se o usuario da sessao pode registrar entrada de lotes
    virtual bool podeRegistrarEntrada() const = 0;
    /// @return true se o usuario da sessao pode registrar vendas
    virtual bool podeRegistrarVenda() const = 0;
    /// @return true se o usuario da sessao pode consultar o estoque (de alguma unidade)
    virtual bool podeConsultarEstoque() const = 0;
    /// @return true se o usuario da sessao precisa informar a unidade na consulta
    virtual bool consultaExigeUnidade() const = 0;

    /**
     * @brief Calcula os KPIs de uma unidade num periodo
     * @details Taxa de ruptura e pereciveis vencidos usam a situacao de hoje
     *          (Relogio::hoje()); lucro, margem e giro usam as vendas de
     *          filtro.inicio ate filtro.fim. So Gerente da Unidade (a propria),
     *          Gestor da Rede e Administrador (informando a unidade).
     * @param filtro unidade e periodo
     * @return os indicadores, ou erro: AcessoNegado, UnidadeNaoInformada ou PeriodoInvalido
     */
    virtual Resultado<Indicadores> consultarIndicadores(const FiltroIndicadores& filtro) = 0;

    /// @return true se o usuario da sessao pode ver os indicadores (KPIs)
    virtual bool podeVerIndicadores() const = 0;
};

#endif
