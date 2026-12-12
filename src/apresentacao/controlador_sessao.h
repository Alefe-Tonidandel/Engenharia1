/**
 * @file controlador_sessao.h
 * @brief ControladorSessao: usuario em operacao e servicos ligados a ele
 */
#ifndef CONTROLADOR_SESSAO_H
#define CONTROLADOR_SESSAO_H

#include <memory>
#include <QObject>
#include "apresentacao_global.h"
#include "fabrica.h"

/**
 * @brief Guarda quem esta operando o sistema e os servicos dessa pessoa
 * @details Nao ha login: a janela escolhe o usuario e o controlador cria,
 *          pela Fabrica, a Sessao e os servicos ligados a ela e ao Banco.
 *          Recebe a Fabrica e o Banco por injecao (so as interfaces da
 *          logica); nunca conhece as classes concretas nem a camada de
 *          acesso a dados. As telas pegam os servicos aqui e sao avisadas
 *          pelo sinal sessaoAlterada() quando o usuario muda.
 */
class APRESENTACAO_API ControladorSessao : public QObject {
    Q_OBJECT

public:
    /**
     * @brief Cria o controlador, ainda sem usuario em operacao
     * @param fabrica fabrica usada para criar sessao e servicos
     * @param banco   repositorio entregue aos servicos (deve viver mais que o controlador)
     * @param parent  objeto pai do Qt
     */
    ControladorSessao(Fabrica& fabrica, Banco& banco, QObject* parent = nullptr);
    ~ControladorSessao() override; ///< apaga os servicos e a sessao

    /// @return numero de usuarios cadastrados
    int quantidadeUsuarios() const;
    /**
     * @brief Usuario cadastrado pela posicao (para montar a lista "Operando como")
     * @param i posicao (0 <= i < quantidadeUsuarios())
     * @return o i-esimo usuario
     */
    const Usuario& usuario(int i) const;

    /**
     * @brief Passa a operar como o usuario de id informado
     * @param idUsuario id do usuario escolhido
     * @return false (e nada muda) se o id nao existir
     */
    bool operarComo(int idUsuario);
    /// @return true se ha um usuario em operacao
    bool temSessao() const;
    /// @return usuario em operacao (exige temSessao())
    const Usuario& usuarioAtual() const;
    /// @return servico de cadastros do usuario atual (exige temSessao())
    ServicoCadastros& cadastros();
    /// @return servico de estoque do usuario atual (exige temSessao())
    ServicoEstoque& estoque();

signals:
    /// O usuario em operacao mudou (os servicos antigos foram apagados)
    void sessaoAlterada();

private:
    Fabrica& fabrica_;                              ///< fabrica injetada
    Banco&   banco_;                                ///< banco injetado
    std::unique_ptr<Sessao>           sessao_;      ///< sessao atual
    std::unique_ptr<ServicoCadastros> cadastros_;   ///< servico ligado a sessao
    std::unique_ptr<ServicoEstoque>   estoque_;     ///< servico ligado a sessao
};

#endif
