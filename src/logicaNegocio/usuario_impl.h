/**
 * @file usuario_impl.h
 * @brief Declaracao de UsuarioBody (corpo) e UsuarioImpl (handle), implementacao da interface Usuario
 */
#ifndef USUARIO_IMPL_H
#define USUARIO_IMPL_H

#include <string>
#include "usuario.h"
#include "handle_body.h"

/**
 * @brief Corpo do usuario: guarda os dados
 */
class LOGICA_API UsuarioBody : public Body {
public:
    UsuarioBody(); ///< usuario vazio
    /// @copydoc UsuarioImpl::UsuarioImpl(int, const std::string&, Perfil, int)
    UsuarioBody(int id, const std::string& nome, Perfil perfil, int idUnidade);
    ~UsuarioBody(); ///< destrutor

    /// @copydoc Usuario::id
    int id() const;
    /// @copydoc Usuario::nome
    const std::string& nome() const;
    /// @copydoc Usuario::perfil
    Perfil perfil() const;
    /// @copydoc Usuario::idUnidade
    int idUnidade() const;

private:
    int         id_;        ///< id
    std::string nome_;      ///< nome
    Perfil      perfil_;    ///< funcao na rede
    int         idUnidade_; ///< unidade (0 = sem unidade)
};

/**
 * @brief Classe concreta de usuario (handle de UsuarioBody)
 * @details Implementa a interface Usuario delegando para o corpo.
 *          Copias compartilham o mesmo corpo.
 */
class LOGICA_API UsuarioImpl : public Usuario, public Handle<UsuarioBody> { 
    public:
        UsuarioImpl(); ///< usuario vazio
        /**
         * @brief Cria um usuario
         * 
         * @param id Identificacao do usuario
         * @param nome Nome do usuario
         * @param perfil Funcao dentro da unidade
         * @param idUnidade Unidade em que ele trabalha. O gestor não é vinculado a unidade 
         */
        UsuarioImpl(int id, const std::string& nome, Perfil perfil, int idUnidade);
        /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o usuario copiado
     */
        UsuarioImpl(const UsuarioImpl& o);
        /**
         * @brief Atribuicao (compartilha o corpo)
         * @param o usuario atribuido
         * @return este objeto
         */
        UsuarioImpl& operator=(const UsuarioImpl& o);
        ~UsuarioImpl(); ///< destrutor

        int id() const override;
        const std::string& nome() const override;
        Perfil perfil() const override;
        int idUnidade() const override;
};

#endif
