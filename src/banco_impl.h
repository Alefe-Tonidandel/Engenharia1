/**
 * @file banco_impl.h
 * @brief Declaracao de BancoBody (corpo) e BancoImpl (handle), implementacao de Banco
 * 
 */
#ifndef BANCO_IMPL_H
#define BANCO_IMPL_H

#include <string>
#include <vector>
#include "banco.h"
#include "produto_impl.h"
#include "lote_impl.h"
#include "venda_impl.h"
#include "handle_body.h"

/**
 * @brief Corpo do banco: guarda os dados em memoria
 * @details Guarda as classes concretas (alocadas com new) em vetores e devolve
 *          as interfaces. O corpo e dono desses objetos e os apaga no destrutor.
 */
class BancoBody : public Body {
public:
    BancoBody();
    ~BancoBody();

    Produto* buscarProduto(const std::string& codigo);
    const Produto* buscarProduto(const std::string& codigo) const;
    void adicionarProduto(const Produto& p);
    int quantidadeProdutos() const;
    const Produto& produto(int i) const;

    const LoteEstoque& adicionarLote(int idUnidade, const std::string& codigoProduto,
                                     int quantidade, const Data& dataEntrada,
                                     const Data& validade);
    int quantidadeLotes() const;
    LoteEstoque& lote(int i);
    const LoteEstoque& lote(int i) const;
    const LoteEstoque* buscarLote(int id) const;

    int saldoValido(int idUnidade, const std::string& codigoProduto,
                    const Data& hoje) const;

    const Venda& adicionarVenda(int idUnidade, const std::string& codigoProduto,
                                int quantidade, const Dinheiro& valorTotal,
                                const Data& data, int idUsuario);
    int quantidadeVendas() const;
    const Venda& venda(int i) const;

private:
    /// apaga todos os objetos guardados e esvazia os vetores
    void limpar();

    // Os vetores guardam ponteiros (correcao da Sprint 7): assim cada objeto
    // fica sempre no mesmo lugar da memoria e as referencias devolvidas por
    // adicionarLote/adicionarVenda/produto continuam validas quando o vetor cresce.
    std::vector<ProdutoImpl*>     produtos_; ///<catalogo
    std::vector<LoteEstoqueImpl*> lotes_;    ///<lotes
    std::vector<VendaImpl*>       vendas_;   ///<vendas
    int proximoIdLote_, proximoIdVenda_;     ///<proximo id de lote e id de venda 
};

/**
 * @brief Implementacao concreta de banco q guarda em memoria (handle de BancoBody)
 * @details Copias do BancoImpl compartilham o mesmo banco (o mesmo corpo).
 *          Os servicos recebem um Banco e trabalham em cima dele.
 */
class BancoImpl : public Banco, public Handle<BancoBody> {
public:
    BancoImpl();
    BancoImpl(const BancoImpl& o);
    BancoImpl& operator=(const BancoImpl& o);
    ~BancoImpl();


    Produto* buscarProduto(const std::string& codigo) override;
    const Produto* buscarProduto(const std::string& codigo) const override;
    void adicionarProduto(const Produto& p) override;
    int quantidadeProdutos() const override;
    const Produto& produto(int i) const override;

    const LoteEstoque& adicionarLote(int idUnidade, const std::string& codigoProduto,
                              int quantidade, const Data& dataEntrada,
                              const Data& validade) override;
    int quantidadeLotes() const override;
    LoteEstoque& lote(int i) override;
    const LoteEstoque& lote (int i) const override;
    const LoteEstoque* buscarLote(int id) const override;

    int saldoValido(int idUnidade, const std::string& codigoProduto,
                    const Data& hoje) const override;


    const Venda& adicionarVenda(int idUnidade, const std::string& codigoProduto,
                         int quantidade, const Dinheiro& valorTotal,
                         const Data& data, int idUsuario) override;
    int quantidadeVendas() const override;
    const Venda& venda(int i) const override;

private:
    const BancoBody& corpo() const { return *pImpl_; } ///<acesso const ao corpo
};

#endif
