/**
 * @file servico_cadastros.h
 * @brief Interface ServicosCadastros - cadastro de produtos e preco
 */
#ifndef SERVICO_CADASTROS_H
#define SERVICO_CADASTROS_H

#include <string>
#include <vector>
#include "tipos.h"
#include "produto.h"

/**
 * @brief Servico de cadastros de produtos e precos
 * @details Catalogo da rede fica disponivel apenas para o gestor da rede e administrador
 * 
 */
class ServicoCadastros {
public:
    virtual ~ServicoCadastros() {} ///< destrutor virtual
    /**
     * @brief Cadastra um produto no catalogo da rede, ainda sem preco
     * @param dados codigo, nome, categoria, custo e estoque minimo
     * @return o produto criado, ou o erro
     */
    virtual Resultado<const Produto*> cadastrarProduto(const DadosProduto& dados) = 0;
    /**
     * @brief Define o preco de venda padrao (vale para todas as unidades)
     * @param codigo codigo do produto
     * @param preco  preco (> 0 e nao menor que o custo)
     * @return o produto alterado, ou o erro
     */
    virtual Resultado<const Produto*> definirPrecoPadrao(const std::string& codigo, const Dinheiro& preco) = 0;
    /// @return true se o usuario da sessao pode usar as operacoes deste servico
    virtual bool podeGerirCatalogo() const = 0;

    /**
     * @brief Categorias que a tela oferece para escolher (sem precisar digitar)
     * @details As categorias padrao da rede (Regras::categoriasPadrao) mais as dos
     *          produtos ja cadastrados, sem repetir e em ordem alfabetica.
     *          Subcategorias usam "/" (ex.: "Mercearia/Graos").
     * @return lista de categorias
     */
    virtual std::vector<std::string> categorias() const = 0;
};

#endif
