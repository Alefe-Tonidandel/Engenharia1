/**
 * @file tela_indicadores.cpp
 * @brief Implementacao de TelaIndicadores
 */
#include "tela_indicadores.h"
#include "ui_tela_indicadores.h"
#include "controlador_sessao.h"
#include "formatacao.h"

namespace {
/// 0,25 -> "25,0%"
QString porcentagem(double x) {
    return QString::number(x * 100.0, 'f', 1).replace('.', ',') + "%";
}
}

TelaIndicadores::TelaIndicadores(ControladorSessao& controlador, QWidget* parent)
    : QWidget(parent), ui_(new Ui::TelaIndicadores), controlador_(controlador) {
    ui_->setupUi(this);
    connect(ui_->btnCalcular, &QPushButton::clicked, this, &TelaIndicadores::calcular);
    connect(&controlador_, &ControladorSessao::sessaoAlterada,
            this, &TelaIndicadores::aoMudarSessao);
}

TelaIndicadores::~TelaIndicadores() { delete ui_; }

void TelaIndicadores::limpar() {
    QLabel* valores[] = {ui_->lblRuptura, ui_->lblVencidos, ui_->lblVendido,
                         ui_->lblCustoVendido, ui_->lblLucro, ui_->lblGiro};
    for (QLabel* l : valores) l->setText("-");
}

void TelaIndicadores::calcular() {
    limpar();
    FiltroIndicadores filtro;
    if (ui_->spnUnidade->isEnabled())
        filtro.idUnidade = ui_->spnUnidade->value();
    filtro.inicio = Formatacao::paraData(ui_->dtInicio->date());
    filtro.fim = Formatacao::paraData(ui_->dtFim->date());

    Resultado<Indicadores> r = controlador_.estoque().consultarIndicadores(filtro);
    if (!r.ok()) {
        Formatacao::mostrarMensagem(ui_->lblMensagem, false, QString::fromStdString(r.mensagem));
        return;
    }
    const Indicadores& k = r.valor;
    ui_->lblRuptura->setText(QString("%1  (%2 de %3 produtos sem estoque válido)")
                                 .arg(porcentagem(k.taxaRuptura()))
                                 .arg(k.produtosEmRuptura()).arg(k.totalProdutos()));
    ui_->lblVencidos->setText(QString("%1 unidade(s)  (%2 a preço de custo)")
                                  .arg(k.quantidadeVencida())
                                  .arg(Formatacao::texto(k.valorVencido())));
    ui_->lblVendido->setText(Formatacao::texto(k.valorVendido()));
    ui_->lblCustoVendido->setText(Formatacao::texto(k.custoVendido()));
    ui_->lblLucro->setText(QString("%1  (%2)").arg(Formatacao::texto(k.lucro()),
                                                   porcentagem(k.margem())));
    ui_->lblGiro->setText(QString("%1  (estoque médio: %2)")
                              .arg(QString::number(k.giro(), 'f', 2).replace('.', ','),
                                   Formatacao::texto(k.estoqueMedio())));
    Formatacao::mostrarMensagem(ui_->lblMensagem, true, QStringLiteral("Indicadores calculados."));
}

void TelaIndicadores::aoMudarSessao() {
    limpar();
    ui_->lblMensagem->clear();
    if (!controlador_.temSessao() || !controlador_.estoque().podeVerIndicadores())
        return;
    // gestor/admin escolhem a unidade; o gerente ve so a propria
    bool escolheUnidade = controlador_.estoque().consultaExigeUnidade();
    ui_->spnUnidade->setEnabled(escolheUnidade);
    if (!escolheUnidade)
        ui_->spnUnidade->setValue(controlador_.usuarioAtual().idUnidade());
    // periodo padrao: ultimos 30 dias ate hoje (data do Relogio da logica)
    QDate hoje = Formatacao::paraQDate(Relogio::hoje());
    ui_->dtFim->setDate(hoje);
    ui_->dtInicio->setDate(hoje.addDays(-30));
    calcular();
}
