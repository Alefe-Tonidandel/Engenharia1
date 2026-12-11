/**
 * @file janela_principal.h
 * @brief Declaracao de JanelaPrincipal (camada de apresentacao)
 */
#ifndef JANELA_PRINCIPAL_H
#define JANELA_PRINCIPAL_H

#include <QMainWindow>
#include "apresentacao_global.h"

class ServicoEstoque;

namespace Ui { class JanelaPrincipal; }

/**
 * @brief Janela principal do sistema
 * @details So conhece a interface ServicoEstoque, recebida por injecao no
 *          construtor: nao cria objetos da logica nem do acesso a dados e nao
 *          tem regra de negocio. O layout fica em ui/janela_principal.ui
 *          (Qt Designer).
 */
class APRESENTACAO_API JanelaPrincipal : public QMainWindow {
    Q_OBJECT

public:
    /**
     * @brief Cria a janela
     * @param estoque servico usado nas consultas (nao e apagado pela janela;
     *                deve viver mais que ela)
     * @param parent  widget pai do Qt
     */
    explicit JanelaPrincipal(ServicoEstoque& estoque, QWidget* parent = nullptr);
    ~JanelaPrincipal() override; ///< destrutor

public slots:
    /// Consulta o estoque pelo servico e preenche a tabela
    void atualizarEstoque();

private:
    Ui::JanelaPrincipal* ui_;   ///< widgets gerados pelo uic a partir do .ui
    ServicoEstoque&      estoque_; ///< servico injetado
};

#endif
