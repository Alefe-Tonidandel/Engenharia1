/**
 * @file usuario.h
 * @brief Interface Usuario
 */
#ifndef USUARIO_H
#define USUARIO_H

#include <string>
#include "tipos.h"

/**
 * @brief Dados para cadastrar um usuario no Banco
 */
struct DadosUsuario {
    int         id;        ///< identificacao do usuario
    std::string nome;      ///< nome completo
    Perfil      perfil;    ///< funcao na rede
    int         idUnidade; ///< unidade (0 = gestor da rede / administrador)
};

/**
 * @brief Funcionario que usa o sistema
 * @details O perfil define o que o usuario pode fazer (ver RegrasPadrao).
 *          A implementacao fica em UsuarioImpl.
 */
class Usuario {
public:
    virtual ~Usuario() {} ///< destrutor virtual

    /// @return id do usuario
    virtual int id() const = 0;
    /// @return nome do usuario
    virtual const std::string& nome() const = 0;
    /// @return funcao do usuario na rede
    virtual Perfil perfil() const = 0;
    /// @return unidade do usuario (0 = sem unidade: gestor da rede ou administrador)
    virtual int idUnidade() const = 0;
};

#endif
