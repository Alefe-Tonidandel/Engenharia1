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
    std::string login;     ///< login usado para entrar no sistema
};

/**
 * @brief Funcionario que usa o sistema
 * @details Cada usuario possui sua identificação e acessos diferentes dependendo da sua função
 * A implementação fica em UsuarioImpl
 * 
 */
class Usuario {
public:
    virtual ~Usuario(){} ///<Destrutor virtual
    virtual int id() const = 0; ///<Identificacao do usuario 
    virtual const std::string& nome() const = 0; ///<Nome do usuario
    virtual Perfil perfil() const = 0; ///<Função do usuario
    virtual int idUnidade() const = 0; ///< Unidade (0 = nao vinculado - gestor da rede)
};

#endif