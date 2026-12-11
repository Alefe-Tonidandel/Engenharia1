/**
 * @file formatacao.cpp
 * @brief Implementacao das funcoes de Formatacao
 */
#include "formatacao.h"
#include <sstream>
#include <QLabel>

namespace Formatacao {

QString texto(const Dinheiro& d) {
    std::ostringstream s;
    s << d;
    return QString::fromStdString(s.str());
}

QString texto(const Data& d) {
    std::ostringstream s;
    s << d;
    return QString::fromStdString(s.str());
}

QString texto(Perfil p) {
    switch (p) {
    case Perfil::OperadorCaixa:    return QStringLiteral("Operador de caixa");
    case Perfil::RepositorEstoque: return QStringLiteral("Repositor de estoque");
    case Perfil::GerenteUnidade:   return QStringLiteral("Gerente da unidade");
    case Perfil::GestorRede:       return QStringLiteral("Gestor da rede");
    case Perfil::Administrador:    return QStringLiteral("Administrador");
    }
    return QString();
}

Data paraData(const QDate& d) { return Data(d.year(), d.month(), d.day()); }

QDate paraQDate(const Data& d) { return QDate(d.ano(), d.mes(), d.dia()); }

Dinheiro paraDinheiro(double reais) { return Dinheiro::reais(reais); }

void mostrarMensagem(QLabel* rotulo, bool sucesso, const QString& mensagem) {
    rotulo->setStyleSheet(sucesso ? QStringLiteral("color: #1b7a2f;")
                                  : QStringLiteral("color: #b3261e;"));
    rotulo->setText(mensagem);
}

}
