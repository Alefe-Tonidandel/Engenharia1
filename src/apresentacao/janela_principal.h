/**
 * @file janela_principal.h
 * @brief Declaracao de JanelaPrincipal (camada de apresentacao)
 */
#ifndef JANELA_PRINCIPAL_H
#define JANELA_PRINCIPAL_H

#include <QMainWindow>
#include "apresentacao_global.h"

class ControladorSessao;
class TelaCadastroProduto;
class TelaEntradaEstoque;
class TelaCaixa;
class TelaConsultaEstoque;
class TelaIndicadores;

namespace Ui { class JanelaPrincipal; }

/**
 * @brief Janela principal: escolha do usuario em operacao e abas dos casos de uso
 * @details Layout em ui/janela_principal.ui (Qt Designer). Nao ha login: o
 *          campo "Operando como" escolhe o usuario. Cada aba (cadastro,
 *          entrada, caixa, consulta) so aparece se o servico do usuario
 *          disser que ele pode usa-la (podeGerirCatalogo, podeRegistrarVenda,
 *          ...): a janela nao repete as regras de perfil da logica.
 */
class APRESENTACAO_API JanelaPrincipal : public QMainWindow {
    Q_OBJECT

public:
    /**
     * @brief Cria a janela e passa a operar como o primeiro usuario cadastrado
     * @param controlador controlador da sessao (injetado; deve viver mais que a janela)
     * @param parent      widget pai do Qt
     */
    explicit JanelaPrincipal(ControladorSessao& controlador, QWidget* parent = nullptr);
    ~JanelaPrincipal() override; ///< destrutor

public slots:
    void escolherUsuario(int indice); ///< item escolhido em cmbUsuario
    void aoMudarSessao();             ///< mostra o perfil e as abas permitidas
    void mostrarSobre();              ///< menu Ajuda > Sobre

private:
    Ui::JanelaPrincipal* ui_;          ///< widgets gerados pelo uic
    ControladorSessao&   controlador_; ///< controlador injetado
    TelaCadastroProduto* telaCadastro_; ///< aba de cadastro (pertence a abas)
    TelaEntradaEstoque*  telaEntrada_;  ///< aba de entrada (pertence a abas)
    TelaCaixa*           telaCaixa_;    ///< aba do caixa (pertence a abas)
    TelaConsultaEstoque* telaConsulta_; ///< aba de consulta (pertence a abas)
    TelaIndicadores*     telaIndicadores_; ///< aba dos KPIs (pertence a abas)
};

#endif
