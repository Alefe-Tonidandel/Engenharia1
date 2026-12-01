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
 * @brief Fabrica abstrata: cria os objetos do sistema devolvendo as interfaces
 * @details Quem chama e dono do objeto criado e deve apaga-lo com delete.
 *          A implementacao concreta e FabricaImpl (fabrica_impl.h).
 */
class Fabrica {
public:
    virtual ~Fabrica() {}
    virtual Banco* criarBanco() = 0;
    virtual Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) = 0;
    virtual Sessao* criarSessao(const Usuario& u) = 0;
    virtual ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco) = 0;
    virtual ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco) = 0;
};

#endif
