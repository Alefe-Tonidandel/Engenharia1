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

    virtual const std::string& nome() const = 0;  ///< nome da categoria ou do produto
    virtual bool ehCategoria() const = 0;         ///< true se for um no composto
    virtual int quantidadeValida() const = 0;     ///< soma dos saldos validos
    virtual int quantidadeVencida() const = 0;    ///< soma dos saldos vencidos
    virtual Dinheiro valorEmEstoque() const = 0;  ///< custo x quantidade valida
    virtual int produtosAbaixoDoMinimo() const = 0; ///< quantos produtos estao abaixo do minimo

    virtual int quantidadeFilhos() const = 0;     ///< filhos diretos (0 numa folha)
    /**
     * @brief Filho direto
     * @param i indice, 0 <= i < quantidadeFilhos()
     * @throw std::out_of_range se o indice for invalido (sempre, numa folha)
     */
    virtual const ComponenteCatalogo& filho(int i) const = 0;
};

#endif
