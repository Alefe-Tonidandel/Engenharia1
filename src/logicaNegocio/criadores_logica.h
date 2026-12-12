/**
 * @file criadores_logica.h
 * @brief Factory Methods da camada de logica: criam usuario e sessao devolvendo as interfaces
 * @details Quem chama (as fabricas) so ve as interfaces Usuario e Sessao; as
 *          classes concretas (UsuarioImpl, SessaoImpl) ficam escondidas no .cpp.
 */
#ifndef CRIADORES_LOGICA_H
#define CRIADORES_LOGICA_H

#include <string>
#include "logica_global.h"
#include "usuario.h"
#include "sessao.h"

/**
 * @brief Cria um usuario
 * @param id identificador do usuario
 * @param nome nome completo
 * @param perfil perfil de acesso
 * @param idUnidade unidade (0 = gestor da rede, sem unidade)
 * @return novo Usuario (apagar com delete)
 */
LOGICA_API Usuario* novoUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade);

/**
 * @brief Abre uma sessao para um usuario
 * @param u usuario logado (a sessao guarda uma copia)
 * @return nova Sessao (apagar com delete)
 */
LOGICA_API Sessao* novaSessao(const Usuario& u);

#endif
