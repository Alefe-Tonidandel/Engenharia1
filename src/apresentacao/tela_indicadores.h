/**
 * @file tela_indicadores.h
 * @brief TelaIndicadores: aba que mostra os KPIs da unidade num periodo
 */
#ifndef TELA_INDICADORES_H
#define TELA_INDICADORES_H

#include <QWidget>
#include "apresentacao_global.h"

class ControladorSessao;
namespace Ui { class TelaIndicadores; }

/**
 * @brief Tela dos indicadores (KPIs): ruptura, vencidos, lucro/margem e giro
 * @details Usa so a interface ServicoEstoque (consultarIndicadores). O Gerente
 *          ve a propria unidade; o Gestor da Rede e o Administrador escolhem a
 *          unidade. O periodo comeca nos ultimos 30 dias ate hoje.
 */
class APRESENTACAO_API TelaIndicadores : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Cria a tela ligada ao controlador da sessao
     * @param controlador controlador da sessao (injetado)
     * @param parent widget pai
     */
    explicit TelaIndicadores(ControladorSessao& controlador, QWidget* parent = nullptr);
    ~TelaIndicadores() override; ///< destrutor

public slots:
    void calcular();        ///< botao Calcular
    void aoMudarSessao();   ///< ajusta a unidade e o periodo ao perfil e calcula

private:
    void limpar();          ///< volta os valores para "-"

    Ui::TelaIndicadores* ui_;          ///< widgets gerados pelo uic
    ControladorSessao&   controlador_; ///< controlador injetado
};

#endif
