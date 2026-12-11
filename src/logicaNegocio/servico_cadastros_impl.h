/**
 * @file servico_cadastros_impl.h
 * @brief Declaracao de ServicoCadastrosBody (corpo) e ServicoCadastrosImpl (handle)
 * 
 */

#ifndef SERVICO_CADASTROS_IMPL_H
#define SERVICO_CADASTROS_IMPL_H

#include "servico_cadastros.h"
#include "sessao.h"
#include "banco.h"
#include "handle_body.h"

/**
 * @brief Corpo do servico de cadastros: regras de negocio do catalogo
 * @details Guarda ponteiros NAO-proprietarios para a Sessao e o Banco:
 *          o destrutor nao apaga nada.
 */
class LOGICA_API ServicoCadastrosBody : public Body {
public:
    ServicoCadastrosBody();
    ServicoCadastrosBody(const Sessao& sessao, Banco& banco);
    ~ServicoCadastrosBody();

    Resultado<const Produto*> cadastrarProduto(const DadosProduto& dados);
    Resultado<const Produto*> definirPrecoPadrao(const std::string& codigo,
                                                 const Dinheiro& preco);
private:
    bool podeGerirCatalogo() const;
    const Sessao* sessao_;
    Banco*        banco_;
};

/**
 * @brief Impelementação concreta de ServicoCadastros (handle de ServicoCadastrosBody)
 * @details Copiar o servico compartilha o corpo (mesma sessao e mesmo banco).
 * 
 */
class LOGICA_API ServicoCadastrosImpl : public ServicoCadastros, public Handle<ServicoCadastrosBody> {
public:
    ServicoCadastrosImpl();
    ServicoCadastrosImpl(const Sessao& sessao, Banco& banco);
    ServicoCadastrosImpl(const ServicoCadastrosImpl& o);
    ServicoCadastrosImpl& operator=(const ServicoCadastrosImpl& o);
    ~ServicoCadastrosImpl();

    Resultado<const Produto*> cadastrarProduto(const DadosProduto& dados) override;
    Resultado<const Produto*> definirPrecoPadrao(const std::string& codigo,
                                          const Dinheiro& preco) override;
};

#endif
