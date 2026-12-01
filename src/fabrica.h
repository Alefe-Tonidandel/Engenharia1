/**
 * @file fabrica.h
 * @brief Fabrica de objetos: unico ponto que conhece as classes concretas
 */
#ifndef FABRICA_H
#define FABRICA_H

#include <string>
#include "tipos.h"
#include "banco.h"
#include "sessao.h"
#include "usuario.h"
#include "servico_cadastros.h"
#include "servico_estoque.h"
#include "handle_body.h"

/**
 * @brief Corpo da fabrica: cria as classes concretas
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
 * @brief Fabrica (handle de FabricaBody)
 * @details Devolve ponteiros para as interfaces; quem chama e dono do objeto
 *          criado e deve apaga-lo com delete.
 */
class Fabrica : public Handle<FabricaBody> {
public:
    Fabrica();
    Fabrica(const Fabrica& o);
    Fabrica& operator=(const Fabrica& o);
    ~Fabrica();

    Banco* criarBanco();
    Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade);
    Sessao* criarSessao(const Usuario& u);
    ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco);
    ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco);
};

#endif
