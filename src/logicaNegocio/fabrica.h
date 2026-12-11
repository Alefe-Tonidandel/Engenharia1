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
    /**
     * @brief Cria o repositorio da familia (Factory Method)
     * @return banco em memoria ou SQLite, conforme a familia
     */
    virtual Banco* criarBanco() = 0;
    /**
     * @brief Cria um usuario (objeto em memoria; para guardar use Banco::adicionarUsuario)
     * @param id        id do usuario
     * @param nome      nome completo
     * @param perfil    funcao na rede
     * @param idUnidade unidade (0 = sem unidade)
     * @return o usuario criado
     */
    virtual Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) = 0;
    /**
     * @brief Cria a sessao de um usuario
     * @param u usuario que vai operar o sistema (deve durar mais que a sessao)
     * @return a sessao criada
     */
    virtual Sessao* criarSessao(const Usuario& u) = 0;
    /**
     * @brief Cria o servico de cadastros (injeta a sessao e o banco)
     * @param sessao sessao do usuario
     * @param banco  repositorio usado pelo servico
     * @return o servico criado
     */
    virtual ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco) = 0;
    /**
     * @brief Cria o servico de estoque (injeta a sessao e o banco)
     * @param sessao sessao do usuario
     * @param banco  repositorio usado pelo servico
     * @return o servico criado
     */
    virtual ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco) = 0;
};

#endif
