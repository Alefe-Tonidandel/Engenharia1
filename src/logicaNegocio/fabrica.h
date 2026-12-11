/**
 * @file fabrica.h
 * @brief Interface Fabrica (padrao abstract factory)
 */
#ifndef FABRICA_H
#define FABRICA_H

#include <string>
#include "tipos.h"
#include "banco.h"
#include "sessao.h"
#include "usuario.h"
#include "servico_cadastros.h"
#include "servico_estoque.h"
#include "servico_autenticacao.h"

/**
 * @brief Fabrica abstrata (padrao Abstract Factory)
 * @details Cria a familia de objetos do sistema devolvendo so as interfaces.
 *          Ha duas familias concretas, no executavel (src/app):
 *          FabricaMemoria (banco em memoria, usada nos testes) e FabricaSQLite
 *          (banco persistente em SQLite). Trocar a familia muda o Banco usado
 *          por todos os servicos sem mudar nenhum deles.
 *
 *          Quem chama e dono do objeto criado e deve apaga-lo com delete.
 */
class Fabrica {
public:
    virtual ~Fabrica() {} ///< destrutor virtual
    /// Cria o repositorio da familia (memoria ou SQLite)
    virtual Banco* criarBanco() = 0;
    /// Cria um usuario (objeto em memoria; para guardar use Banco::adicionarUsuario)
    virtual Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) = 0;
    /// Cria a sessao de um usuario
    virtual Sessao* criarSessao(const Usuario& u) = 0;
    /// Cria o servico de cadastros ligado a sessao e ao banco recebidos
    virtual ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco) = 0;
    /// Cria o servico de estoque ligado a sessao e ao banco recebidos
    virtual ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco) = 0;
    /// Cria o servico de autenticacao ligado ao banco recebido
    virtual ServicoAutenticacao* criarServicoAutenticacao(Banco& banco) = 0;
};

#endif
