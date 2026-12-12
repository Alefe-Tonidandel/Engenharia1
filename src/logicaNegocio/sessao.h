/**
 * @file sessao.h
 * @brief Interface Sessao
 */
#ifndef SESSAO_H
#define SESSAO_H

#include "usuario.h"

/**
 * @brief Sessao do usuario que esta operando o sistema
 * @details Nao ha login: a interface escolhe o usuario e a Fabrica cria a
 *          Sessao. Os servicos consultam a Sessao para saber o perfil e a unidade.
 */
class Sessao {
public:
    virtual ~Sessao() {} ///< destrutor virtual
    /// @return usuario desta sessao
    virtual const Usuario& usuario() const = 0;
};

#endif
