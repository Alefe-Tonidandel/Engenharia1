/**
 * @file tela_consulta_estoque.cpp
 * @brief Implementacao de TelaConsultaEstoque
 */
#include "tela_consulta_estoque.h"
#include "ui_tela_consulta_estoque.h"
#include <QBrush>
#include <QColor>
#include <QFont>
#include <QHeaderView>
#include "controlador_sessao.h"
#include "formatacao.h"

namespace {
/// Cria o item da arvore para um no do Composite e, recursivamente, para os filhos
QTreeWidgetItem* criarItem(const ComponenteCatalogo& no) {
    QTreeWidgetItem* item = new QTreeWidgetItem();
    item->setText(0, QString::fromStdString(no.nome()));
    item->setText(1, QString::number(no.quantidadeValida()));
    item->setText(2, QString::number(no.quantidadeVencida()));
    item->setText(3, Formatacao::texto(no.valorEmEstoque()));
    if (no.ehCategoria()) {
        item->setText(4, QString::number(no.produtosAbaixoDoMinimo()));
        QFont negrito = item->font(0);
        negrito.setBold(true);
        item->setFont(0, negrito);
    } else {
        item->setText(4, no.produtosAbaixoDoMinimo() > 0 ? QStringLiteral("sim") : QString());
        if (no.produtosAbaixoDoMinimo() > 0)
            for (int c = 0; c < 5; ++c) item->setForeground(c, QBrush(QColor("#b3261e")));
    }
    for (int i = 0; i < no.quantidadeFilhos(); ++i)
        item->addChild(criarItem(no.filho(i)));
    return item;
}
}

TelaConsultaEstoque::TelaConsultaEstoque(ControladorSessao& controlador, QWidget* parent)
    : QWidget(parent), ui_(new Ui::TelaConsultaEstoque), controlador_(controlador) {
    ui_->setupUi(this);
    ui_->arvoreCatalogo->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    connect(ui_->btnConsultar, &QPushButton::clicked, this, &TelaConsultaEstoque::consultar);
    connect(&controlador_, &ControladorSessao::sessaoAlterada,
            this, &TelaConsultaEstoque::aoMudarSessao);
}

TelaConsultaEstoque::~TelaConsultaEstoque() { delete ui_; }

void TelaConsultaEstoque::consultar() {
    ui_->arvoreCatalogo->clear();
    FiltroEstoque filtro;
    if (ui_->spnUnidade->isEnabled())
        filtro.idUnidade = ui_->spnUnidade->value();
    filtro.categoria = ui_->edtCategoria->text().trimmed().toStdString();

    Resultado<std::shared_ptr<const ComponenteCatalogo> > r =
        controlador_.estoque().consultarCatalogo(filtro);
    if (!r.ok()) {
        Formatacao::mostrarMensagem(ui_->lblMensagem, false, QString::fromStdString(r.mensagem));
        return;
    }
    ui_->arvoreCatalogo->addTopLevelItem(criarItem(*r.valor));
    ui_->arvoreCatalogo->expandAll();
    Formatacao::mostrarMensagem(ui_->lblMensagem, true,
        QString("%1 unidade(s) válida(s), %2 produto(s) abaixo do mínimo.")
            .arg(r.valor->quantidadeValida()).arg(r.valor->produtosAbaixoDoMinimo()));
}

void TelaConsultaEstoque::aoMudarSessao() {
    ui_->arvoreCatalogo->clear();
    ui_->lblMensagem->clear();
    if (!controlador_.temSessao() || !controlador_.estoque().podeConsultarEstoque())
        return;
    // gestor/admin escolhem a unidade; os demais consultam so a propria
    bool escolheUnidade = controlador_.estoque().consultaExigeUnidade();
    ui_->spnUnidade->setEnabled(escolheUnidade);
    if (!escolheUnidade)
        ui_->spnUnidade->setValue(controlador_.usuarioAtual().idUnidade());
    consultar();
}
