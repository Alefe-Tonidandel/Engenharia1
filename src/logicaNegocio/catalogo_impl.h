/**
 * @file catalogo_impl.h
 * @brief Classes concretas do Composite do catalogo: ItemCatalogo e CategoriaCatalogo
 * @details Estas classes nao usam Handle/Body: a arvore e montada uma vez por
 *          consulta, cada no tem um unico dono (o pai, via unique_ptr) e nunca e
 *          copiado, entao nao ha corpo para compartilhar.
 */
#ifndef CATALOGO_IMPL_H
#define CATALOGO_IMPL_H

#include <memory>
#include <string>
#include <vector>
#include "logica_global.h"
#include "componente_catalogo.h"
#include "item_estoque.h"

/**
 * @brief Folha do Composite: um produto com a sua situacao de estoque
 */
class LOGICA_API ItemCatalogo : public ComponenteCatalogo {
public:
    /**
     * @brief Cria a folha
     * @param item  situacao do estoque do produto (consulta de estoque)
     * @param custo custo unitario do produto
     */
    ItemCatalogo(const ItemEstoque& item, const Dinheiro& custo);
    ~ItemCatalogo() override; ///< destrutor

    const std::string& nome() const override;
    const std::string& codigo() const override;
    bool ehCategoria() const override;
    int quantidadeValida() const override;
    int quantidadeVencida() const override;
    Dinheiro valorEmEstoque() const override;
    int produtosAbaixoDoMinimo() const override;
    int quantidadeFilhos() const override;
    const ComponenteCatalogo& filho(int i) const override;

    /// @return linha da consulta de estoque deste produto
    const ItemEstoque& item() const;

private:
    ItemEstoque item_;  ///< situacao do estoque
    Dinheiro    custo_; ///< custo unitario
};

/**
 * @brief Parte composta do Composite: uma categoria com subcategorias e produtos
 */
class LOGICA_API CategoriaCatalogo : public ComponenteCatalogo {
public:
    /// @param nome nome da categoria (ex.: "Mercearia")
    explicit CategoriaCatalogo(const std::string& nome);
    ~CategoriaCatalogo() override; ///< destrutor (apaga os filhos)
    CategoriaCatalogo(const CategoriaCatalogo&) = delete;            ///< nao copiavel
    CategoriaCatalogo& operator=(const CategoriaCatalogo&) = delete; ///< nao copiavel

    /**
     * @brief Adiciona um filho (a categoria passa a ser dona dele)
     * @param filho subcategoria ou produto
     */
    void adicionar(std::unique_ptr<ComponenteCatalogo> filho);
    /**
     * @brief Subcategoria direta com esse nome, criada se ainda nao existir
     * @param nome nome da subcategoria
     * @return a subcategoria (pertence a esta categoria)
     */
    CategoriaCatalogo& subcategoria(const std::string& nome);

    const std::string& nome() const override;
    const std::string& codigo() const override;
    bool ehCategoria() const override;
    int quantidadeValida() const override;
    int quantidadeVencida() const override;
    Dinheiro valorEmEstoque() const override;
    int produtosAbaixoDoMinimo() const override;
    int quantidadeFilhos() const override;
    const ComponenteCatalogo& filho(int i) const override;

private:
    std::string nome_;                                        ///< nome da categoria
    std::vector<std::unique_ptr<ComponenteCatalogo> > filhos_; ///< filhos, na ordem de insercao
};

#endif
