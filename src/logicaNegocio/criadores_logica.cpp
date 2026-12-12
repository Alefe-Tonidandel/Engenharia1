/**
 * @file criadores_logica.cpp
 * @brief Implementacao dos Factory Methods da camada de logica
 */
#include "criadores_logica.h"
#include "usuario_impl.h"
#include "sessao_impl.h"

Usuario* novoUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) {
    return new UsuarioImpl(id, nome, perfil, idUnidade);
}

Sessao* novaSessao(const Usuario& u) {
    return new SessaoImpl(u);
}
