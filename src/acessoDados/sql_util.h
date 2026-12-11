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
/**
 * @brief Data para texto ISO
 * @param d data
 * @return texto "aaaa-mm-dd"
 */
QString textoData(const Data& d);
/**
 * @brief Texto ISO para Data
 * @param v coluna com "aaaa-mm-dd"
 * @return a data
 */
Data lerData(const QVariant& v);
/**
 * @brief std::string para QString (UTF-8)
 * @param s texto
 * @return o mesmo texto em QString
 */
QString texto(const std::string& s);
/**
 * @brief Coluna de texto para std::string (UTF-8)
 * @param v coluna
 * @return o texto
 */
std::string lerTexto(const QVariant& v);
/**
 * @brief Dinheiro para a coluna inteira
 * @param d valor
 * @return valor em centavos
 */
qlonglong centavos(const Dinheiro& d);
/**
 * @brief Coluna inteira para Dinheiro
 * @param v coluna com centavos
 * @return o valor
 */
Dinheiro lerDinheiro(const QVariant& v);
/**
 * @brief Prepara uma consulta na conexao do Singleton
 * @param comando SQL com marcadores (?)
 * @return a consulta preparada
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
