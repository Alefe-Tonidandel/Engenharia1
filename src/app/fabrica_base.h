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

    /**
     * @brief Factory Method: cada familia decide qual Banco criar
     * @return o banco da familia
     */
    virtual Banco* criarBanco() = 0;

    /// @copydoc Fabrica::criarUsuario
    Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade);
    /// @copydoc Fabrica::criarSessao
    Sessao* criarSessao(const Usuario& u);
    /// @copydoc Fabrica::criarServicoCadastros
    ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco);
    /// @copydoc Fabrica::criarServicoEstoque
    ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco);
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

protected:
    FabricaHandle() : Fabrica(), Handle<CorpoFabrica>() {}                ///< corpo padrao
    /// @param corpo corpo ja construido (com parametros)
    explicit FabricaHandle(CorpoFabrica* corpo) : Fabrica(), Handle<CorpoFabrica>(corpo) {}
    /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o fabrica copiada
     */
    FabricaHandle(const FabricaHandle& o) : Fabrica(), Handle<CorpoFabrica>(o) {}
    /**
     * @brief Atribuicao (compartilha o corpo)
     * @param o fabrica atribuida
     * @return esta fabrica
     */
    FabricaHandle& operator=(const FabricaHandle& o) {
        Handle<CorpoFabrica>::operator=(o);
        return *this;
    }
};

#endif
