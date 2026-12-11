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
 * @brief Corpo da sessao: guarda o usuario da sessao
 */
class LOGICA_API SessaoBody : public Body {
public:
    SessaoBody();                        ///<Sessao c usuario vazio
    /// @copydoc SessaoImpl::SessaoImpl(const Usuario&)
    explicit SessaoBody(const Usuario& u);
    ~SessaoBody(); ///< destrutor

    /// @copydoc Sessao::usuario
    const Usuario& usuario() const;

private:
    UsuarioImpl usuario_; ///< copia do usuario da sessao
};

/**
 * @brief Classe concreta de sessao (handle de SessaoBody)
 */
class LOGICA_API SessaoImpl: public Sessao, public Handle<SessaoBody> {
    public: 
        SessaoImpl(); ///<Sessao c usuario vazio
        /**
         * @brief Cria a sessao de um usuario
         * @param u usuario que vai operar (a sessao guarda uma copia)
         */
        explicit SessaoImpl(const Usuario& u);
        /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o sessao copiado
     */
        SessaoImpl(const SessaoImpl& o);
        /**
         * @brief Atribuicao (compartilha o corpo)
         * @param o sessao atribuido
         * @return este objeto
         */
        SessaoImpl& operator=(const SessaoImpl& o);
        ~SessaoImpl(); ///<destrutor

        const Usuario& usuario() const override;
};

#endif
