/**
 * @file indicadores.h
 * @brief Struct FiltroIndicadores e classe Indicadores: os KPIs da rede
 */
#ifndef INDICADORES_H
#define INDICADORES_H

#include <optional>
#include "logica_global.h"
#include "data.h"
#include "dinheiro.h"

/**
 * @brief Parametro da consulta de indicadores: unidade e periodo
 * @details O Gestor da Rede e o Administrador precisam informar a unidade; o
 *          Gerente so ve a propria (a unidade pode ficar vazia).
 */
struct FiltroIndicadores {
    std::optional<int> idUnidade; ///< unidade (obrigatoria para gestor/admin)
    Data inicio;                  ///< primeiro dia do periodo (inclusive)
    Data fim;                     ///< ultimo dia do periodo (inclusive)
};

/**
 * @brief Os KPIs da Especificacao de Requisitos, de uma unidade num periodo
 * @details Tipo de valor (como FiltroEstoque): so guarda os numeros calculados
 *          por ServicoEstoque::consultarIndicadores e devolve os KPIs prontos.
 *          - Taxa de ruptura = produtos sem estoque valido / total de produtos
 *          - Pereciveis vencidos = unidades (e custo) em lotes vencidos hoje
 *          - Giro de estoque = custo do que foi vendido / valor medio do estoque
 *          - Lucro = valor vendido - custo do que foi vendido; margem = lucro / vendido
 */
class LOGICA_API Indicadores {
public:
    Indicadores();   ///< tudo zerado
    /**
     * @brief Cria os indicadores a partir dos valores calculados
     * @param totalProdutos produtos do catalogo
     * @param produtosEmRuptura produtos sem estoque valido na unidade
     * @param quantidadeVencida unidades em lotes vencidos
     * @param valorVencido custo das unidades vencidas
     * @param valorVendido soma do valor das vendas do periodo
     * @param custoVendido soma de quantidade vendida x custo do produto
     * @param estoqueMedio valor medio do estoque no periodo, a preco de custo
     */
    Indicadores(int totalProdutos, int produtosEmRuptura, int quantidadeVencida,
                const Dinheiro& valorVencido, const Dinheiro& valorVendido,
                const Dinheiro& custoVendido, const Dinheiro& estoqueMedio);
    /**
     * @brief Construtor de copia
     * @param o indicadores copiados
     */
    Indicadores(const Indicadores& o);
    /**
     * @brief Atribuicao
     * @param o indicadores atribuidos
     * @return estes indicadores
     */
    Indicadores& operator=(const Indicadores& o);
    ~Indicadores();  ///< destrutor

    /// @return produtos do catalogo
    int totalProdutos() const;
    /// @return produtos com estoque valido zero na unidade
    int produtosEmRuptura() const;
    /// @return taxa de ruptura, de 0 a 1 (0,25 = 25% dos produtos sem estoque)
    double taxaRuptura() const;
    /// @return unidades em lotes vencidos
    int quantidadeVencida() const;
    /// @return custo das unidades vencidas
    const Dinheiro& valorVencido() const;
    /// @return valor das vendas do periodo
    const Dinheiro& valorVendido() const;
    /// @return custo do que foi vendido no periodo (CMV)
    const Dinheiro& custoVendido() const;
    /// @return valorVendido - custoVendido
    Dinheiro lucro() const;
    /// @return margem = lucro / valor vendido, de 0 a 1 (0 se nao houve venda)
    double margem() const;
    /// @return valor medio do estoque no periodo, a preco de custo
    const Dinheiro& estoqueMedio() const;
    /// @return giro = custo vendido / estoque medio (0 se o estoque medio for zero)
    double giro() const;

private:
    int      totalProdutos_;      ///< produtos do catalogo
    int      produtosEmRuptura_;  ///< produtos sem estoque valido
    int      quantidadeVencida_;  ///< unidades vencidas
    Dinheiro valorVencido_;       ///< custo das unidades vencidas
    Dinheiro valorVendido_;       ///< valor das vendas
    Dinheiro custoVendido_;       ///< custo do que foi vendido
    Dinheiro estoqueMedio_;       ///< valor medio do estoque
};

#endif
