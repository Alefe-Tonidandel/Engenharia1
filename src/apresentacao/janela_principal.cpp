/**
 * @file janela_principal.cpp
 * @brief Implementacao de JanelaPrincipal
 */
#include "janela_principal.h"
#include "ui_janela_principal.h"

#include <sstream>
#include <QString>
#include <QTableWidgetItem>
#include "servico_estoque.h"

namespace {
/// Converte uma Data da logica para texto dd/mm/aaaa
QString textoData(const Data& d) {
    std::ostringstream s;
    s << d;
    return QString::fromStdString(s.str());
}
}

JanelaPrincipal::JanelaPrincipal(ServicoEstoque& estoque, QWidget* parent)
    : QMainWindow(parent), ui_(new Ui::JanelaPrincipal), estoque_(estoque) {
    ui_->setupUi(this);
    connect(ui_->btnAtualizar, &QPushButton::clicked,
            this, &JanelaPrincipal::atualizarEstoque);
    atualizarEstoque();
}

JanelaPrincipal::~JanelaPrincipal() {
    delete ui_;
}

void JanelaPrincipal::atualizarEstoque() {
    Resultado<std::vector<ItemEstoque> > r = estoque_.consultarEstoque(FiltroEstoque());
    ui_->tabelaEstoque->setRowCount(0);
    if (!r.ok()) {
        ui_->statusbar->showMessage(QString::fromStdString(r.mensagem));
        return;
    }
    const std::vector<ItemEstoque>& itens = r.valor;
    ui_->tabelaEstoque->setRowCount(static_cast<int>(itens.size()));
    for (int i = 0; i < static_cast<int>(itens.size()); ++i) {
        const ItemEstoque& it = itens[i];
        QString validade = it.temValidade() ? textoData(it.validadeMaisProxima()) : QString("-");
        QStringList colunas = {
            QString::fromStdString(it.codigoProduto()), QString::fromStdString(it.nome()),
            QString::number(it.quantidade()), QString::number(it.quantidadeVencida()),
            QString::number(it.estoqueMinimo()), validade};
        for (int c = 0; c < colunas.size(); ++c)
            ui_->tabelaEstoque->setItem(i, c, new QTableWidgetItem(colunas[c]));
    }
    ui_->statusbar->showMessage(QString("%1 produto(s)").arg(itens.size()));
}
