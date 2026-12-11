/**
 * @file tela_cadastro_produto.cpp
 * @brief Implementacao de TelaCadastroProduto
 */
#include "tela_cadastro_produto.h"
#include "ui_tela_cadastro_produto.h"
#include "controlador_sessao.h"
#include "formatacao.h"

TelaCadastroProduto::TelaCadastroProduto(ControladorSessao& controlador, QWidget* parent)
    : QWidget(parent), ui_(new Ui::TelaCadastroProduto), controlador_(controlador) {
    ui_->setupUi(this);
    connect(ui_->btnCadastrar, &QPushButton::clicked, this, &TelaCadastroProduto::cadastrar);
    connect(ui_->btnDefinirPreco, &QPushButton::clicked, this, &TelaCadastroProduto::definirPreco);
    connect(&controlador_, &ControladorSessao::sessaoAlterada,
            this, &TelaCadastroProduto::aoMudarSessao);
}

TelaCadastroProduto::~TelaCadastroProduto() { delete ui_; }

void TelaCadastroProduto::cadastrar() {
    DadosProduto d = {ui_->edtCodigo->text().trimmed().toStdString(),
                      ui_->edtNome->text().trimmed().toStdString(),
                      ui_->edtCategoria->text().trimmed().toStdString(),
                      Formatacao::paraDinheiro(ui_->spnCusto->value()),
                      ui_->spnEstoqueMinimo->value()};
    Resultado<const Produto*> r = controlador_.cadastros().cadastrarProduto(d);
    if (!r.ok()) {
        Formatacao::mostrarMensagem(ui_->lblMensagem, false, QString::fromStdString(r.mensagem));
        return;
    }
    Formatacao::mostrarMensagem(ui_->lblMensagem, true,
        QString("Produto %1 cadastrado (sem preço até definir o preço padrão).")
            .arg(QString::fromStdString(r.valor->codigo())));
    ui_->edtCodigoPreco->setText(ui_->edtCodigo->text().trimmed());
    ui_->edtCodigo->clear();
    ui_->edtNome->clear();
}

void TelaCadastroProduto::definirPreco() {
    Resultado<const Produto*> r = controlador_.cadastros().definirPrecoPadrao(
        ui_->edtCodigoPreco->text().trimmed().toStdString(),
        Formatacao::paraDinheiro(ui_->spnPreco->value()));
    if (!r.ok()) {
        Formatacao::mostrarMensagem(ui_->lblMensagem, false, QString::fromStdString(r.mensagem));
        return;
    }
    Formatacao::mostrarMensagem(ui_->lblMensagem, true,
        QString("Preço de %1 definido: %2.")
            .arg(QString::fromStdString(r.valor->codigo()), Formatacao::texto(r.valor->preco())));
}

void TelaCadastroProduto::aoMudarSessao() { ui_->lblMensagem->clear(); }
