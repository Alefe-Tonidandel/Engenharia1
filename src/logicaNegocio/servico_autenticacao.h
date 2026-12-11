/**
 * @file servico_autenticacao.h
 * @brief Interface ServicoAutenticacao
 */
#ifndef SERVICO_AUTENTICACAO_H
#define SERVICO_AUTENTICACAO_H

#include <memory>
#include <string>
#include "tipos.h"
#include "sessao.h"

/**
 * @brief Servico de entrada no sistema (login)
 * @details Confere login e senha contra os usuarios do Banco e abre a Sessao
 *          que os outros servicos recebem.
 */
class ServicoAutenticacao {
public:
    virtual ~ServicoAutenticacao() {} ///< destrutor virtual
    /**
     * @brief Entra no sistema
     * @param login login do usuario
     * @param senha senha em texto (nao e guardada)
     * @return a sessao do usuario, ou CampoVazio / CredenciaisInvalidas
     */
    virtual Resultado<std::shared_ptr<Sessao> > entrar(const std::string& login,
                                                       const std::string& senha) = 0;
};

#endif
