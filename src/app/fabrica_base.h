/**
 * @file fabrica_base.h
 * @brief Base das fabricas concretas: FabricaBaseBody (Factory Method) e FabricaHandle
 */
#ifndef FABRICA_BASE_H
#define FABRICA_BASE_H

#include <string>
#include "fabrica.h"
#include "handle_body.h"

/**
 * @brief Corpo comum das fabricas concretas
 * @details Cria os objetos que sao iguais nas duas familias (usuario, sessao
 *          e servicos, estes com as RegrasAplicacao). O unico produto que muda
 *          entre as familias e o Banco: criarBanco() e um Factory Method que
 *          cada corpo concreto implementa (FabricaMemoriaBody, FabricaSQLiteBody).
 *
 *          Fica no executavel (biblioteca estatica composicao), fora das tres
 *          DLLs, porque e ela que liga logicaNegocio e acessoDados.
 */
class FabricaBaseBody : public Body {
public:
    FabricaBaseBody();           ///< construtor
    virtual ~FabricaBaseBody();  ///< destrutor virtual

    /// Factory Method: cada familia decide qual Banco criar
    virtual Banco* criarBanco() = 0;

    Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade);
    Sessao* criarSessao(const Usuario& u);
    ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco);
    ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco);
    ServicoAutenticacao* criarServicoAutenticacao(Banco& banco);
};

/**
 * @brief Handle generico das fabricas: implementa Fabrica delegando ao corpo
 * @tparam CorpoFabrica corpo concreto (deriva de FabricaBaseBody)
 * @details Copias compartilham o mesmo corpo.
 */
template <class CorpoFabrica>
class FabricaHandle : public Fabrica, public Handle<CorpoFabrica> {
public:
    Banco* criarBanco() override { return this->pImpl_->criarBanco(); }
    Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) override {
        return this->pImpl_->criarUsuario(id, nome, perfil, idUnidade);
    }
    Sessao* criarSessao(const Usuario& u) override { return this->pImpl_->criarSessao(u); }
    ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco) override {
        return this->pImpl_->criarServicoCadastros(sessao, banco);
    }
    ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco) override {
        return this->pImpl_->criarServicoEstoque(sessao, banco);
    }
    ServicoAutenticacao* criarServicoAutenticacao(Banco& banco) override {
        return this->pImpl_->criarServicoAutenticacao(banco);
    }

protected:
    FabricaHandle() : Fabrica(), Handle<CorpoFabrica>() {}                ///< corpo padrao
    explicit FabricaHandle(CorpoFabrica* corpo) : Fabrica(), Handle<CorpoFabrica>(corpo) {} ///< corpo pronto
    FabricaHandle(const FabricaHandle& o) : Fabrica(), Handle<CorpoFabrica>(o) {} ///< compartilha o corpo
    FabricaHandle& operator=(const FabricaHandle& o) {                     ///< compartilha o corpo
        Handle<CorpoFabrica>::operator=(o);
        return *this;
    }
};

#endif
