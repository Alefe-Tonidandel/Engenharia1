/**
 * @file tela_cadastro_produto.h
 * @brief Declaracao de TelaCadastroProduto (camada de apresentacao)
 */
#ifndef TELA_CADASTRO_PRODUTO_H
#define TELA_CADASTRO_PRODUTO_H

#include <QWidget>
#include "apresentacao_global.h"

class ControladorSessao;
namespace Ui { class TelaCadastroProduto; }

/**
 * @brief Tela do Gestor da Rede: cadastro de produtos e preco padrao
 * @details Layout em ui/tela_cadastro_produto.ui (Qt Designer). A tela so chama os servicos do
 *          ControladorSessao e mostra o Resultado; as regras ficam na logica.
 */
class APRESENTACAO_API TelaCadastroProduto : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Cria a tela
     * @param controlador fonte dos servicos do usuario em operacao
     * @param parent      widget pai do Qt
     */
    explicit TelaCadastroProduto(ControladorSessao& controlador, QWidget* parent = nullptr);
    ~TelaCadastroProduto() override; ///< destrutor

public slots:
    void cadastrar();       ///< botao Cadastrar produto
    void definirPreco();    ///< botao Definir preco
    void aoMudarSessao();   ///< limpa a mensagem e recarrega as categorias

private:
    void carregarCategorias(); ///< preenche a lista de categorias (mantem o texto digitado)

    Ui::TelaCadastroProduto*            ui_;          ///< widgets gerados pelo uic
    ControladorSessao& controlador_; ///< controlador injetado
};

#endif
