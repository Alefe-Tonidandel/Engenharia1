/**
 * @file sessao_impl.h
 * @brief Declaracao de SessaoBody (corpo) e SessaoImpl (handle), implementacao de Sessao
 * 
 */

#ifndef SESSAO_IMPL_H
#define SESSAO_IMPL_H

#include "sessao.h"
#include "usuario_impl.h"
#include "handle_body.h"

/**
 * @brief Corpo da sessao: guarda o usuario logado
 */
class LOGICA_API SessaoBody : public Body {
public:
    SessaoBody();                        ///<Sessao c usuario vazio
    explicit SessaoBody(const Usuario& u);
    ~SessaoBody();

    const Usuario& usuario() const;

private:
    UsuarioImpl usuario_; ///<Copia do usuario logado
};

/**
 * @brief Classe concreta de sessao (handle de SessaoBody)
 */
class LOGICA_API SessaoImpl: public Sessao, public Handle<SessaoBody> {
    public: 
        SessaoImpl(); ///<Sessao c usuario vazio
        explicit SessaoImpl(const Usuario& u);
        SessaoImpl(const SessaoImpl& o); ///<construtor de copia (compartilha o corpo)
        SessaoImpl& operator=(const SessaoImpl& o); ///<operador de atribuicao (compartilha o corpo)
        ~SessaoImpl(); ///<destrutor

        const Usuario& usuario() const override;
};

#endif
