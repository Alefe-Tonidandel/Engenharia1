/**
 * @file componente_catalogo.h
 * @brief Interface ComponenteCatalogo (padrao Composite)
 */
#ifndef COMPONENTE_CATALOGO_H
#define COMPONENTE_CATALOGO_H

#include <string>
#include "dinheiro.h"

/**
 * @brief No da arvore do catalogo: uma categoria ou um produto
 * @details Padrao Composite. A categoria (CategoriaCatalogo) e a parte
 *          composta e o produto (ItemCatalogo) e a folha. Quem percorre a
 *          arvore (por exemplo a tela de consulta) trata os dois do mesmo
 *          jeito: os totais de uma categoria sao a soma dos totais dos filhos,
 *          em qualquer profundidade (ex.: "Mercearia/Graos").
 */
class ComponenteCatalogo {
public:
    virtual ~ComponenteCatalogo() {} ///< destrutor virtual

    /// @return nome da categoria ou do produto
    virtual const std::string& nome() const = 0;
    /// @return codigo do produto (vazio numa categoria)
    virtual const std::string& codigo() const = 0;
    /// @return true se for um no composto (categoria)
    virtual bool ehCategoria() const = 0;
    /// @return soma dos saldos validos
    virtual int quantidadeValida() const = 0;
    /// @return soma dos saldos vencidos
    virtual int quantidadeVencida() const = 0;
    /// @return custo x quantidade valida
    virtual Dinheiro valorEmEstoque() const = 0;
    /// @return quantos produtos estao abaixo do minimo (0 ou 1 numa folha)
    virtual int produtosAbaixoDoMinimo() const = 0;

    /// @return numero de filhos diretos (0 numa folha)
    virtual int quantidadeFilhos() const = 0;
    /**
     * @brief Filho direto
     * @param i indice, 0 <= i < quantidadeFilhos()
     * @return o i-esimo filho
     * @throw std::out_of_range se o indice for invalido (sempre, numa folha)
     */
    virtual const ComponenteCatalogo& filho(int i) const = 0;
};

#endif
