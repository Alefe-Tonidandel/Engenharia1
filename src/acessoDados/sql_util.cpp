/**
 * @file sql_util.cpp
 * @brief Implementacao das funcoes internas dos mappers
 */
#include "sql_util.h"
#include <QSqlError>
#include <QStringList>
#include "conexao_banco.h"
#include "erro_persistencia.h"

namespace sql {

QString textoData(const Data& d) {
    return QString::asprintf("%04d-%02d-%02d", d.ano(), d.mes(), d.dia());
}

Data lerData(const QVariant& v) {
    QStringList partes = v.toString().split('-');
    if (partes.size() != 3)
        throw ErroPersistencia("Data invalida no banco: " + v.toString().toStdString());
    return Data(partes[0].toInt(), partes[1].toInt(), partes[2].toInt());
}

QString texto(const std::string& s) { return QString::fromStdString(s); }

std::string lerTexto(const QVariant& v) { return v.toString().toStdString(); }

qlonglong centavos(const Dinheiro& d) { return static_cast<qlonglong>(d.centavos()); }

Dinheiro lerDinheiro(const QVariant& v) { return Dinheiro::centavosExatos(v.toLongLong()); }

QSqlQuery preparar(const char* comando) {
    QSqlQuery q(ConexaoBanco::instancia().banco());
    if (!q.prepare(QString::fromUtf8(comando)))
        throw ErroPersistencia("SQL invalido: " + q.lastError().text().toStdString());
    return q;
}

void executar(QSqlQuery& q, const char* contexto) {
    if (!q.exec())
        throw ErroPersistencia(std::string(contexto) + ": " +
                               q.lastError().text().toStdString());
}

}
