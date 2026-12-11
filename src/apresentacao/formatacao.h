/**
 * @file formatacao.h
 * @brief Conversoes entre os tipos da logica e os tipos/widgets do Qt
 */
#ifndef FORMATACAO_H
#define FORMATACAO_H

#include <QDate>
#include <QString>
#include "apresentacao_global.h"
#include "data.h"
#include "dinheiro.h"
#include "tipos.h"

class QLabel;

/**
 * @brief Funcoes de apresentacao (so formatam; nenhuma regra de negocio)
 */
namespace Formatacao {
/**
 * @brief Valor para exibir
 * @param d valor
 * @return texto no formato "R$ 22,40"
 */
APRESENTACAO_API QString texto(const Dinheiro& d);
/**
 * @brief Data para exibir
 * @param d data
 * @return texto no formato "30/10/2026"
 */
APRESENTACAO_API QString texto(const Data& d);
/**
 * @brief Nome do perfil para exibir
 * @param p perfil
 * @return nome legivel (ex.: "Operador de caixa")
 */
APRESENTACAO_API QString texto(Perfil p);
/**
 * @brief Converte a data do Qt para a da logica
 * @param d data do Qt
 * @return a mesma data como Data
 */
APRESENTACAO_API Data paraData(const QDate& d);
/**
 * @brief Converte a data da logica para a do Qt
 * @param d data da logica
 * @return a mesma data como QDate
 */
APRESENTACAO_API QDate paraQDate(const Data& d);
/**
 * @brief Converte o valor digitado em reais
 * @param reais valor do campo (ex.: 11.2)
 * @return o valor em Dinheiro (centavos)
 */
APRESENTACAO_API Dinheiro paraDinheiro(double reais);
/**
 * @brief Mostra o resultado de uma operacao num QLabel (verde ou vermelho)
 * @param rotulo   label de mensagem da tela
 * @param sucesso  true se a operacao deu certo
 * @param mensagem texto a mostrar
 */
APRESENTACAO_API void mostrarMensagem(QLabel* rotulo, bool sucesso, const QString& mensagem);
}

#endif
