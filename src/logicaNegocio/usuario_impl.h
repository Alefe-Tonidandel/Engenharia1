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
    UsuarioBody();
    UsuarioBody(int id, const std::string& nome, Perfil perfil, int idUnidade);
    ~UsuarioBody();

    int id() const;
    const std::string& nome() const;
    Perfil perfil() const;
    int idUnidade() const;

private:
    int         id_;
    std::string nome_;
    Perfil      perfil_;
    int         idUnidade_;
};

/**
 * @brief Classe concreta de usuario (handle de UsuarioBody)
 * @details Implementa a interface Usuario delegando para o corpo.
 *          Copias compartilham o mesmo corpo.
 */
class LOGICA_API UsuarioImpl : public Usuario, public Handle<UsuarioBody> { 
    public:
        UsuarioImpl();
        /**
         * @brief Cria um usuario
         * 
         * @param id Identificacao do usuario
         * @param nome Nome do usuario
         * @param perfil Funcao dentro da unidade
         * @param idUnidade Unidade em que ele trabalha. O gestor não é vinculado a unidade 
         */
        UsuarioImpl(int id, const std::string& nome, Perfil perfil, int idUnidade);
        UsuarioImpl(const UsuarioImpl& o); ///<Construtor de copia (compartilha o corpo)
        UsuarioImpl& operator=(const UsuarioImpl& o);///<Operador de atribuicao (compartilha o corpo)
        ~UsuarioImpl();///<Destrutor

        int id() const override;
        const std::string& nome() const override;
        Perfil perfil() const override;
        int idUnidade() const override;
};

#endif
