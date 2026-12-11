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
/// "R$ 22,40"
APRESENTACAO_API QString texto(const Dinheiro& d);
/// "30/10/2026"
APRESENTACAO_API QString texto(const Data& d);
/// Nome do perfil para exibir (ex.: "Operador de caixa")
APRESENTACAO_API QString texto(Perfil p);
/// QDate do Qt -> Data da logica
APRESENTACAO_API Data paraData(const QDate& d);
/// Data da logica -> QDate do Qt
APRESENTACAO_API QDate paraQDate(const Data& d);
/// Valor digitado em reais -> Dinheiro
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
