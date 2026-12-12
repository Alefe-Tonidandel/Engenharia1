/**
 * @file catalogo_impl.cpp
 * @brief Implementacao de ItemCatalogo e CategoriaCatalogo
 */
#include "catalogo_impl.h"
#include <stdexcept>

// ---- ItemCatalogo (folha) ----
ItemCatalogo::ItemCatalogo(const ItemEstoque& item, const Dinheiro& custo)
    : ComponenteCatalogo(), item_(item), custo_(custo) {}
ItemCatalogo::~ItemCatalogo() {}

const std::string& ItemCatalogo::nome() const { return item_.nome(); }
const std::string& ItemCatalogo::codigo() const { return item_.codigoProduto(); }
bool ItemCatalogo::ehCategoria() const { return false; }
int ItemCatalogo::quantidadeValida() const { return item_.quantidade(); }
int ItemCatalogo::quantidadeVencida() const { return item_.quantidadeVencida(); }
Dinheiro ItemCatalogo::valorEmEstoque() const { return custo_ * item_.quantidade(); }
int ItemCatalogo::produtosAbaixoDoMinimo() const { return item_.abaixoDoMinimo() ? 1 : 0; }
int ItemCatalogo::quantidadeFilhos() const { return 0; }
const ComponenteCatalogo& ItemCatalogo::filho(int) const {
    throw std::out_of_range("ItemCatalogo e uma folha: nao tem filhos");
}
const ItemEstoque& ItemCatalogo::item() const { return item_; }

// ---- CategoriaCatalogo (composto) ----
CategoriaCatalogo::CategoriaCatalogo(const std::string& nome)
    : ComponenteCatalogo(), nome_(nome), filhos_() {}
CategoriaCatalogo::~CategoriaCatalogo() {}

void CategoriaCatalogo::adicionar(std::unique_ptr<ComponenteCatalogo> filho) {
    filhos_.push_back(std::move(filho));
}

CategoriaCatalogo& CategoriaCatalogo::subcategoria(const std::string& nome) {
    for (size_t i = 0; i < filhos_.size(); ++i)
        if (filhos_[i]->ehCategoria() && filhos_[i]->nome() == nome)
            return static_cast<CategoriaCatalogo&>(*filhos_[i]);
    CategoriaCatalogo* nova = new CategoriaCatalogo(nome);
    filhos_.push_back(std::unique_ptr<ComponenteCatalogo>(nova));
    return *nova;
}

const std::string& CategoriaCatalogo::nome() const { return nome_; }
const std::string& CategoriaCatalogo::codigo() const {
    static const std::string vazio;   // categoria nao tem codigo
    return vazio;
}
bool CategoriaCatalogo::ehCategoria() const { return true; }

int CategoriaCatalogo::quantidadeValida() const {
    int total = 0;
    for (size_t i = 0; i < filhos_.size(); ++i) total += filhos_[i]->quantidadeValida();
    return total;
}
int CategoriaCatalogo::quantidadeVencida() const {
    int total = 0;
    for (size_t i = 0; i < filhos_.size(); ++i) total += filhos_[i]->quantidadeVencida();
    return total;
}
Dinheiro CategoriaCatalogo::valorEmEstoque() const {
    int64_t centavos = 0;
    for (size_t i = 0; i < filhos_.size(); ++i) centavos += filhos_[i]->valorEmEstoque().centavos();
    return Dinheiro::centavosExatos(centavos);
}
int CategoriaCatalogo::produtosAbaixoDoMinimo() const {
    int total = 0;
    for (size_t i = 0; i < filhos_.size(); ++i) total += filhos_[i]->produtosAbaixoDoMinimo();
    return total;
}
int CategoriaCatalogo::quantidadeFilhos() const { return static_cast<int>(filhos_.size()); }
const ComponenteCatalogo& CategoriaCatalogo::filho(int i) const {
    if (i < 0 || i >= static_cast<int>(filhos_.size()))
        throw std::out_of_range("indice de filho invalido");
    return *filhos_[i];
}
