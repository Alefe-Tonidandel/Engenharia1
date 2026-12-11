/**
 * @file sql_util.h
 * @brief Funcoes internas dos mappers: conversao de tipos e execucao de SQL
 * @details Uso interno da DLL acessoDados (nao exportado).
 */
#ifndef SQL_UTIL_H
#define SQL_UTIL_H

#include <string>
#include <QSqlQuery>
#include <QString>
#include <QVariant>
#include "data.h"
#include "dinheiro.h"

namespace sql {
/// Data -> "aaaa-mm-dd"
QString textoData(const Data& d);
/// "aaaa-mm-dd" -> Data
Data lerData(const QVariant& v);
/// std::string -> QString (UTF-8)
QString texto(const std::string& s);
/// QVariant de texto -> std::string (UTF-8)
std::string lerTexto(const QVariant& v);
/// Dinheiro -> centavos
qlonglong centavos(const Dinheiro& d);
/// centavos -> Dinheiro
Dinheiro lerDinheiro(const QVariant& v);
/**
 * @brief Prepara uma consulta na conexao do Singleton
 * @throw ErroPersistencia se o SQL nao compilar
 */
QSqlQuery preparar(const char* comando);
/**
 * @brief Executa a consulta preparada
 * @param q        consulta com os valores ja ligados
 * @param contexto o que estava sendo feito (vai na mensagem de erro)
 * @throw ErroPersistencia se o SQLite recusar
 */
void executar(QSqlQuery& q, const char* contexto);
}

#endif
