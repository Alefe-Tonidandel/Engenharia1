/**
 * @file tela_consulta_estoque.h
 * @brief Declaracao de TelaConsultaEstoque (camada de apresentacao)
 */
#ifndef TELA_CONSULTA_ESTOQUE_H
#define TELA_CONSULTA_ESTOQUE_H

#include <QWidget>
#include "apresentacao_global.h"

class ControladorSessao;
namespace Ui { class TelaConsultaEstoque; }

/**
 * @brief Tela de consulta: arvore categoria > produto (Composite) com os totais
 * @details Layout em ui/tela_consulta_estoque.ui (Qt Designer). A tela so chama os servicos do
 *          ControladorSessao e mostra o Resultado; as regras ficam na logica.
 */
class APRESENTACAO_API TelaConsultaEstoque : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Cria a tela
     * @param controlador fonte dos servicos do usuario em operacao
     * @param parent      widget pai do Qt
     */
    explicit TelaConsultaEstoque(ControladorSessao& controlador, QWidget* parent = nullptr);
    ~TelaConsultaEstoque() override; ///< destrutor

public slots:
    void consultar();       ///< botao Consultar
    void aoMudarSessao();   ///< ajusta o campo unidade ao perfil e consulta

protected:
    /**
     * @brief Ao abrir a aba, atualiza a lista de categorias (pode ter categoria nova)
     * @param e evento do Qt
     */
    void showEvent(QShowEvent* e) override;

private:
    void carregarCategorias(); ///< "(todas)" + as categorias do catalogo

    Ui::TelaConsultaEstoque*            ui_;          ///< widgets gerados pelo uic
    ControladorSessao& controlador_; ///< controlador injetado
};

#endif
