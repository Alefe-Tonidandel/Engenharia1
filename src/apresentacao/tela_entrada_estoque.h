/**
 * @file tela_entrada_estoque.h
 * @brief Declaracao de TelaEntradaEstoque (camada de apresentacao)
 */
#ifndef TELA_ENTRADA_ESTOQUE_H
#define TELA_ENTRADA_ESTOQUE_H

#include <QWidget>
#include "apresentacao_global.h"

class ControladorSessao;
namespace Ui { class TelaEntradaEstoque; }

/**
 * @brief Tela do Repositor/Gerente: entrada de lotes na propria unidade
 * @details Layout em ui/tela_entrada_estoque.ui (Qt Designer). A tela so chama os servicos do
 *          ControladorSessao e mostra o Resultado; as regras ficam na logica.
 */
class APRESENTACAO_API TelaEntradaEstoque : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Cria a tela
     * @param controlador fonte dos servicos do usuario em operacao
     * @param parent      widget pai do Qt
     */
    explicit TelaEntradaEstoque(ControladorSessao& controlador, QWidget* parent = nullptr);
    ~TelaEntradaEstoque() override; ///< destrutor

public slots:
    void registrar();       ///< botao Registrar entrada
    void aoMudarSessao();   ///< limpa a lista quando o usuario muda

private:
    Ui::TelaEntradaEstoque*            ui_;          ///< widgets gerados pelo uic
    ControladorSessao& controlador_; ///< controlador injetado
};

#endif
