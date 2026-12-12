/**
 * @file servico_cadastros_impl.h
 * @brief ServicoCadastrosBody (corpo) e ServicoCadastrosGenerico (handle),
 *        parametrizados pelas regras de negocio (inversao de controle)
 */
#ifndef SERVICO_CADASTROS_IMPL_H
#define SERVICO_CADASTROS_IMPL_H

#include <algorithm>
#include <vector>
#include "logica_global.h"
#include "servico_cadastros.h"
#include "sessao.h"
#include "banco.h"
#include "handle_body.h"
#include "regras_negocio.h"

/**
 * @brief Corpo do servico de cadastros: fluxo dos casos de uso do catalogo
 * @tparam Regras classe de regras (ex.: RegrasPadrao) que decide quem pode
 *                gerir o catalogo
 * @details Guarda ponteiros NAO-proprietarios para a Sessao e o Banco:
 *          o destrutor nao apaga nada.
 */
template <class Regras>
class ServicoCadastrosBody : public Body {
public:
    ServicoCadastrosBody();                                 ///< sem sessao: tudo e negado
    /**
     * @brief Recebe as dependencias (injecao pelo construtor)
     * @param sessao sessao do usuario (nao e copiada: deve durar mais que o servico)
     * @param banco  repositorio usado nas operacoes
     */
    ServicoCadastrosBody(const Sessao& sessao, Banco& banco);
    ~ServicoCadastrosBody();                                ///< destrutor

    /// @copydoc ServicoCadastros::cadastrarProduto
    Resultado<const Produto*> cadastrarProduto(const DadosProduto& dados);
    /// @copydoc ServicoCadastros::definirPrecoPadrao
    Resultado<const Produto*> definirPrecoPadrao(const std::string& codigo,
                                                 const Dinheiro& preco);
    /// @return true se ha sessao e o perfil e aceito por Regras::podeGerirCatalogo
    bool podeGerirCatalogo() const;
    /// @copydoc ServicoCadastros::categorias
    std::vector<std::string> categorias() const;
private:
    const Sessao* sessao_; ///< sessao do usuario (nao-proprietario)
    Banco*        banco_;  ///< repositorio
};

/**
 * @brief Implementacao concreta de ServicoCadastros (handle de ServicoCadastrosBody)
 * @tparam Regras classe de regras de negocio
 * @details Copiar o servico compartilha o corpo (mesma sessao e mesmo banco).
 */
template <class Regras>
class ServicoCadastrosGenerico : public ServicoCadastros,
                                 public Handle<ServicoCadastrosBody<Regras> > {
public:
    ServicoCadastrosGenerico();                                       ///< sem sessao
    /**
     * @brief Recebe as dependencias (injecao pelo construtor)
     * @param sessao sessao do usuario (nao e copiada: deve durar mais que o servico)
     * @param banco  repositorio usado nas operacoes
     */
    ServicoCadastrosGenerico(const Sessao& sessao, Banco& banco);
    /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o servico copiado
     */
    ServicoCadastrosGenerico(const ServicoCadastrosGenerico& o);
    /**
     * @brief Atribuicao (compartilha o corpo)
     * @param o servico atribuido
     * @return este servico
     */
    ServicoCadastrosGenerico& operator=(const ServicoCadastrosGenerico& o);
    ~ServicoCadastrosGenerico();                                      ///< destrutor

    Resultado<const Produto*> cadastrarProduto(const DadosProduto& dados) override;
    Resultado<const Produto*> definirPrecoPadrao(const std::string& codigo,
                                                 const Dinheiro& preco) override;
    bool podeGerirCatalogo() const override;
    std::vector<std::string> categorias() const override;
};

// ======================= implementacao do template =======================

template <class Regras>
ServicoCadastrosBody<Regras>::ServicoCadastrosBody()
    : Body(), sessao_(nullptr), banco_(nullptr) {}

template <class Regras>
ServicoCadastrosBody<Regras>::ServicoCadastrosBody(const Sessao& sessao, Banco& banco)
    : Body(), sessao_(&sessao), banco_(&banco) {}

template <class Regras>
ServicoCadastrosBody<Regras>::~ServicoCadastrosBody() {}

template <class Regras>
std::vector<std::string> ServicoCadastrosBody<Regras>::categorias() const {
    std::vector<std::string> lista = Regras::categoriasPadrao();
    if (banco_)
        for (int i = 0; i < banco_->quantidadeProdutos(); ++i)
            lista.push_back(banco_->produto(i).categoria());
    std::sort(lista.begin(), lista.end());
    lista.erase(std::unique(lista.begin(), lista.end()), lista.end());
    return lista;
}

template <class Regras>
bool ServicoCadastrosBody<Regras>::podeGerirCatalogo() const {
    if (!sessao_ || !banco_) return false;
    return Regras::podeGerirCatalogo(sessao_->usuario().perfil());
}

template <class Regras>
Resultado<const Produto*>
ServicoCadastrosBody<Regras>::cadastrarProduto(const DadosProduto& d) {
    typedef Resultado<const Produto*> Res;
    if (!podeGerirCatalogo())
        return Res::falha(Erro::AcessoNegado, "Perfil sem permissao para cadastrar produto");
    if (d.codigo.empty() || d.nome.empty() || d.categoria.empty())
        return Res::falha(Erro::CampoVazio, "Codigo, nome e categoria sao obrigatorios");
    if (d.custo.centavos() < 0)
        return Res::falha(Erro::CustoInvalido, "Custo negativo");
    if (d.estoqueMinimo < 0)
        return Res::falha(Erro::QuantidadeInvalida, "Estoque minimo negativo");
    if (banco_->buscarProduto(d.codigo))
        return Res::falha(Erro::Duplicado, "Codigo ja cadastrado");

    try {
        // o banco cria o produto (fica sem preco ate definirPrecoPadrao)
        const Produto& p = banco_->adicionarProduto(d);
        return Res::sucesso(&p);
    } catch (const ErroPersistencia& e) {
        return Res::falha(Erro::FalhaPersistencia, e.what());
    }
}

template <class Regras>
Resultado<const Produto*>
ServicoCadastrosBody<Regras>::definirPrecoPadrao(const std::string& codigo,
                                                 const Dinheiro& preco) {
    typedef Resultado<const Produto*> Res;
    if (!podeGerirCatalogo())
        return Res::falha(Erro::AcessoNegado, "Perfil sem permissao para definir preco");
    Produto* p = banco_->buscarProduto(codigo);
    if (!p)
        return Res::falha(Erro::NaoEncontrado, "Produto inexistente");
    if (preco.centavos() <= 0 || preco < p->custo())
        return Res::falha(Erro::PrecoAbaixoDoCusto,
                          "Preco deve ser maior que zero e nao menor que o custo");

    Dinheiro anterior = p->preco();
    p->setPreco(preco);                   // vale para todas as unidades
    try {
        banco_->atualizarProduto(*p);
    } catch (const ErroPersistencia& e) {
        p->setPreco(anterior);            // nao gravou: volta o preco antigo
        return Res::falha(Erro::FalhaPersistencia, e.what());
    }
    return Res::sucesso(p);
}

template <class Regras>
ServicoCadastrosGenerico<Regras>::ServicoCadastrosGenerico()
    : ServicoCadastros(), Handle<ServicoCadastrosBody<Regras> >() {}

template <class Regras>
ServicoCadastrosGenerico<Regras>::ServicoCadastrosGenerico(const Sessao& sessao, Banco& banco)
    : ServicoCadastros(),
      Handle<ServicoCadastrosBody<Regras> >(new ServicoCadastrosBody<Regras>(sessao, banco)) {}

template <class Regras>
ServicoCadastrosGenerico<Regras>::ServicoCadastrosGenerico(const ServicoCadastrosGenerico& o)
    : ServicoCadastros(), Handle<ServicoCadastrosBody<Regras> >(o) {}

template <class Regras>
ServicoCadastrosGenerico<Regras>&
ServicoCadastrosGenerico<Regras>::operator=(const ServicoCadastrosGenerico& o) {
    Handle<ServicoCadastrosBody<Regras> >::operator=(o);
    return *this;
}

template <class Regras>
ServicoCadastrosGenerico<Regras>::~ServicoCadastrosGenerico() {}

template <class Regras>
Resultado<const Produto*>
ServicoCadastrosGenerico<Regras>::cadastrarProduto(const DadosProduto& d) {
    return this->pImpl_->cadastrarProduto(d);
}

template <class Regras>
Resultado<const Produto*>
ServicoCadastrosGenerico<Regras>::definirPrecoPadrao(const std::string& codigo,
                                                     const Dinheiro& preco) {
    return this->pImpl_->definirPrecoPadrao(codigo, preco);
}

template <class Regras>
bool ServicoCadastrosGenerico<Regras>::podeGerirCatalogo() const {
    return this->pImpl_->podeGerirCatalogo();
}

template <class Regras>
std::vector<std::string> ServicoCadastrosGenerico<Regras>::categorias() const {
    return this->pImpl_->categorias();
}

/// @cond INTERNO
// As regras padrao sao instanciadas uma unica vez, dentro da DLL
// (servico_cadastros_impl.cpp); os outros componentes importam de la.
extern template class LOGICA_API ServicoCadastrosBody<RegrasPadrao>;
extern template class LOGICA_API ServicoCadastrosGenerico<RegrasPadrao>;
/// @endcond

/// Servico de cadastros com as regras padrao da rede
typedef ServicoCadastrosGenerico<RegrasPadrao> ServicoCadastrosImpl;

#endif
