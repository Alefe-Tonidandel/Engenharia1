/**
 * @file fabrica_memoria.h
 * @brief Familia em memoria da Abstract Factory: FabricaMemoria
 */
#ifndef FABRICA_MEMORIA_H
#define FABRICA_MEMORIA_H

#include "aplicacao_global.h"
#include "fabrica.h"

/**
 * @brief Fabrica concreta da familia em memoria (nada e gravado em disco)
 * @details So conhece INTERFACES: cada objeto vem do Factory Method do seu
 *          modulo (novoBancoEmMemoria, novoUsuario, novaSessao,
 *          novoServicoCadastros, novoServicoEstoque), que esconde a classe
 *          concreta. Nao tem estado, por isso nao usa Handle/Body.
 */
class APLICACAO_API FabricaMemoria : public Fabrica {
public:
    FabricaMemoria();                                   ///< construtor
    /**
     * @brief Construtor de copia (a fabrica nao tem estado)
     * @param o fabrica copiada
     */
    FabricaMemoria(const FabricaMemoria& o);
    /**
     * @brief Atribuicao (a fabrica nao tem estado)
     * @param o fabrica atribuida
     * @return esta fabrica
     */
    FabricaMemoria& operator=(const FabricaMemoria& o);
    ~FabricaMemoria() override;                         ///< destrutor

    /// @return novo banco vazio, guardado so na memoria
    Banco* criarBanco() override;
    /// @copydoc Fabrica::criarUsuario
    Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) override;
    /// @copydoc Fabrica::criarSessao
    Sessao* criarSessao(const Usuario& u) override;
    /// @copydoc Fabrica::criarServicoCadastros
    ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco) override;
    /// @copydoc Fabrica::criarServicoEstoque
    ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco) override;
};

#endif
