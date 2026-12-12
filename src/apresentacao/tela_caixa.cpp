/**
 * @file tela_caixa.cpp
 * @brief Implementacao de TelaCaixa
 */
#include "tela_caixa.h"
#include "ui_tela_caixa.h"
#include "controlador_sessao.h"
#include "formatacao.h"

TelaCaixa::TelaCaixa(ControladorSessao& controlador, QWidget* parent)
    : QWidget(parent), ui_(new Ui::TelaCaixa), controlador_(controlador), totalCentavos_(0) {
    ui_->setupUi(this);
    connect(ui_->btnVender, &QPushButton::clicked, this, &TelaCaixa::vender);
    connect(ui_->edtCodigo, &QLineEdit::returnPressed, this, &TelaCaixa::vender);
    connect(&controlador_, &ControladorSessao::sessaoAlterada, this, &TelaCaixa::aoMudarSessao);
}

TelaCaixa::~TelaCaixa() { delete ui_; }

void TelaCaixa::vender() {
    Resultado<const Venda*> r = controlador_.estoque().registrarVenda(
        ui_->edtCodigo->text().trimmed().toStdString(), ui_->spnQuantidade->value());
    if (!r.ok()) {
        Formatacao::mostrarMensagem(ui_->lblMensagem, false, QString::fromStdString(r.mensagem));
        return;
    }
    const Venda& v = *r.valor;
    QString texto = QString("Venda %1: %2 x %3 = %4")
                        .arg(v.id()).arg(v.quantidade())
                        .arg(QString::fromStdString(v.codigoProduto()))
                        .arg(Formatacao::texto(v.valorTotal()));
    ui_->lstVendas->addItem(texto);
    totalCentavos_ += v.valorTotal().centavos();
    ui_->lblTotal->setText("Total da sessão: " +
                           Formatacao::texto(Dinheiro::centavosExatos(totalCentavos_)));
    Formatacao::mostrarMensagem(ui_->lblMensagem, true, texto);
    ui_->spnQuantidade->setValue(1);
    ui_->edtCodigo->clear();
    ui_->edtCodigo->setFocus();
}

void TelaCaixa::aoMudarSessao() {
    ui_->lblMensagem->clear();
    ui_->lstVendas->clear();
    totalCentavos_ = 0;
    ui_->lblTotal->setText("Total da sessão: " + Formatacao::texto(Dinheiro()));
}
