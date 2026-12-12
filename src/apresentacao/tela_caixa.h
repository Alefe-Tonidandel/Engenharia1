/**
 * @file tela_caixa.h
 * @brief Declaracao de TelaCaixa (camada de apresentacao)
 */
#ifndef TELA_CAIXA_H
#define TELA_CAIXA_H

#include <QWidget>
#include "apresentacao_global.h"

class ControladorSessao;
namespace Ui { class TelaCaixa; }

/**
 * @brief Tela do Operador de Caixa: registro de vendas
 * @details Layout em ui/tela_caixa.ui (Qt Designer). A tela so chama os servicos do
 *          ControladorSessao e mostra o Resultado; as regras ficam na logica.
 */
class APRESENTACAO_API TelaCaixa : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Cria a tela
     * @param controlador fonte dos servicos do usuario em operacao
     * @param parent      widget pai do Qt
     */
    explicit TelaCaixa(ControladorSessao& controlador, QWidget* parent = nullptr);
    ~TelaCaixa() override; ///< destrutor

public slots:
    void vender();          ///< botao Registrar venda
    void aoMudarSessao();   ///< zera a lista e o total quando o usuario muda

private:
    Ui::TelaCaixa*            ui_;          ///< widgets gerados pelo uic
    ControladorSessao& controlador_; ///< controlador injetado
    long long totalCentavos_;   ///< soma das vendas desta sessao
};

#endif
