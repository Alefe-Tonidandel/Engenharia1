/**
 * @file janela_principal.cpp
 * @brief Implementacao de JanelaPrincipal
 */
#include "janela_principal.h"
#include "ui_janela_principal.h"
#include <QMessageBox>
#include "controlador_sessao.h"
#include "formatacao.h"
#include "tela_cadastro_produto.h"
#include "tela_entrada_estoque.h"
#include "tela_caixa.h"
#include "tela_consulta_estoque.h"
#include "tela_indicadores.h"

JanelaPrincipal::JanelaPrincipal(ControladorSessao& controlador, QWidget* parent)
    : QMainWindow(parent), ui_(new Ui::JanelaPrincipal), controlador_(controlador),
      telaCadastro_(nullptr), telaEntrada_(nullptr), telaCaixa_(nullptr), telaConsulta_(nullptr),
      telaIndicadores_(nullptr) {
    ui_->setupUi(this);

    telaCadastro_ = new TelaCadastroProduto(controlador_);
    telaEntrada_  = new TelaEntradaEstoque(controlador_);
    telaCaixa_    = new TelaCaixa(controlador_);
    telaConsulta_ = new TelaConsultaEstoque(controlador_);
    telaIndicadores_ = new TelaIndicadores(controlador_);
    ui_->abas->addTab(telaCaixa_, "Caixa");
    ui_->abas->addTab(telaEntrada_, "Entrada de estoque");
    ui_->abas->addTab(telaConsulta_, "Consulta de estoque");
    ui_->abas->addTab(telaCadastro_, "Cadastro de produtos");
    ui_->abas->addTab(telaIndicadores_, "Indicadores");

    for (int i = 0; i < controlador_.quantidadeUsuarios(); ++i) {
        const Usuario& u = controlador_.usuario(i);
        ui_->cmbUsuario->addItem(QString("%1 (%2)").arg(QString::fromStdString(u.nome()),
                                                        Formatacao::texto(u.perfil())),
                                 u.id());
    }

    connect(&controlador_, &ControladorSessao::sessaoAlterada,
            this, &JanelaPrincipal::aoMudarSessao);
    connect(ui_->cmbUsuario, &QComboBox::currentIndexChanged,
            this, &JanelaPrincipal::escolherUsuario);
    connect(ui_->actionSair, &QAction::triggered, this, &QWidget::close);
    connect(ui_->actionSobre, &QAction::triggered, this, &JanelaPrincipal::mostrarSobre);

    if (ui_->cmbUsuario->count() > 0)
        escolherUsuario(ui_->cmbUsuario->currentIndex());
}

JanelaPrincipal::~JanelaPrincipal() { delete ui_; }

void JanelaPrincipal::escolherUsuario(int indice) {
    if (indice >= 0)
        controlador_.operarComo(ui_->cmbUsuario->itemData(indice).toInt());
}

void JanelaPrincipal::aoMudarSessao() {
    if (!controlador_.temSessao()) return;
    const Usuario& u = controlador_.usuarioAtual();
    ui_->lblPerfil->setText(u.idUnidade() > 0
        ? QString("Unidade %1").arg(u.idUnidade())
        : QStringLiteral("Rede (todas as unidades)"));

    // a decisao de quem pode o que e dos servicos (regras da logica)
    ServicoEstoque& e = controlador_.estoque();
    QTabWidget* abas = ui_->abas;
    abas->setTabVisible(abas->indexOf(telaCadastro_), controlador_.cadastros().podeGerirCatalogo());
    abas->setTabVisible(abas->indexOf(telaEntrada_), e.podeRegistrarEntrada());
    abas->setTabVisible(abas->indexOf(telaCaixa_), e.podeRegistrarVenda());
    abas->setTabVisible(abas->indexOf(telaConsulta_), e.podeConsultarEstoque());
    abas->setTabVisible(abas->indexOf(telaIndicadores_), e.podeVerIndicadores());
    if (!abas->isTabVisible(abas->currentIndex())) {
        for (int i = 0; i < abas->count(); ++i)
            if (abas->isTabVisible(i)) { abas->setCurrentIndex(i); break; }
    }
    ui_->statusbar->showMessage(QString("Operando como %1 - %2")
                                    .arg(QString::fromStdString(u.nome()),
                                         Formatacao::texto(u.perfil())));
}

void JanelaPrincipal::mostrarSobre() {
    QMessageBox::about(this, "Bom-Preço",
        "Controle de estoque e vendas por lote.\n"
        "Engenharia de Software - Sprint 10.\n\n"
        "Componentes: bompreco.exe, logicaNegocio.dll, acessoDados.dll e apresentacao.dll.");
}
