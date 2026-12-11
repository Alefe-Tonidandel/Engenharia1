/**
 * @file fabrica_impl.h
 * @brief Declaracao de FabricaBody (corpo) e FabricaImpl (handle), implementacao de Fabrica
 */
#ifndef FABRICA_IMPL_H
#define FABRICA_IMPL_H

#include <string>
#include "fabrica.h"
#include "handle_body.h"

/**
 * @brief Corpo da fabrica: unico ponto que conhece as classes concretas
 * @details Fica no executavel (biblioteca estatica composicao), fora das
 *          tres DLLs, porque e ela que liga logicaNegocio e acessoDados.
 */
class FabricaBody : public Body {
public:
    FabricaBody();
    ~FabricaBody();

    Banco* criarBanco();
    Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade);
    Sessao* criarSessao(const Usuario& u);
    ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco);
    ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco);
};

/**
 * @brief Fabrica concreta (handle de FabricaBody)
 * @details Implementa a interface Fabrica so delegando para o corpo.
 *          Copias da FabricaImpl compartilham o mesmo corpo.
 */
class FabricaImpl : public Fabrica, public Handle<FabricaBody> {
public:
    FabricaImpl();
    FabricaImpl(const FabricaImpl& o);
    FabricaImpl& operator=(const FabricaImpl& o);
    ~FabricaImpl();

    Banco* criarBanco() override;
    Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) override;
    Sessao* criarSessao(const Usuario& u) override;
    ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco) override;
    ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco) override;
};

#endif
