/**
 * @file tela_entrada_estoque.cpp
 * @brief Implementacao de TelaEntradaEstoque
 */
#include "tela_entrada_estoque.h"
#include "ui_tela_entrada_estoque.h"
#include "controlador_sessao.h"
#include "formatacao.h"

TelaEntradaEstoque::TelaEntradaEstoque(ControladorSessao& controlador, QWidget* parent)
    : QWidget(parent), ui_(new Ui::TelaEntradaEstoque), controlador_(controlador) {
    ui_->setupUi(this);
    ui_->dtValidade->setDate(QDate::currentDate().addDays(7));
    connect(ui_->btnRegistrar, &QPushButton::clicked, this, &TelaEntradaEstoque::registrar);
    connect(&controlador_, &ControladorSessao::sessaoAlterada,
            this, &TelaEntradaEstoque::aoMudarSessao);
}

TelaEntradaEstoque::~TelaEntradaEstoque() { delete ui_; }

void TelaEntradaEstoque::registrar() {
    Resultado<const LoteEstoque*> r = controlador_.estoque().registrarEntrada(
        ui_->edtCodigo->text().trimmed().toStdString(), ui_->spnQuantidade->value(),
        Formatacao::paraData(ui_->dtValidade->date()));
    if (!r.ok()) {
        Formatacao::mostrarMensagem(ui_->lblMensagem, false, QString::fromStdString(r.mensagem));
        return;
    }
    const LoteEstoque& l = *r.valor;
    QString texto = QString("Lote %1: %2 x %3, unidade %4, validade %5")
                        .arg(l.id()).arg(l.quantidadeInicial())
                        .arg(QString::fromStdString(l.codigoProduto())).arg(l.idUnidade())
                        .arg(Formatacao::texto(l.validade()));
    ui_->lstRegistros->addItem(texto);
    Formatacao::mostrarMensagem(ui_->lblMensagem, true, "Entrada registrada. " + texto);
}

void TelaEntradaEstoque::aoMudarSessao() {
    ui_->lblMensagem->clear();
    ui_->lstRegistros->clear();
}
