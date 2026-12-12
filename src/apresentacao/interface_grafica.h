/**
 * @file interface_grafica.h
 * @brief Interface publica de apresentacao.dll: cria a janela principal
 * @details O executavel e os testes de GUI so incluem este cabecalho da camada
 *          de apresentacao. As telas (JanelaPrincipal, TelaCaixa, ...) e o
 *          ControladorSessao ficam escondidos dentro da DLL.
 */
#ifndef INTERFACE_GRAFICA_H
#define INTERFACE_GRAFICA_H

#include "apresentacao_global.h"
#include "fabrica.h"

class QMainWindow;

/**
 * @brief Cria a janela principal do Bom-Preco ligada a fabrica e ao banco
 * @details A fabrica e o banco sao injetados (so as interfaces): a janela cria,
 *          por meio da fabrica, a sessao e os servicos do usuario escolhido em
 *          "Operando como". A janela e dona do controlador que cria; a fabrica
 *          e o banco continuam sendo de quem chamou e precisam viver mais que
 *          a janela.
 * @param fabrica fabrica da familia escolhida pela aplicacao
 * @param banco   banco onde os dados sao lidos e gravados
 * @return janela nova, ainda escondida; quem chama e o dono (delete)
 */
APRESENTACAO_API QMainWindow* novaJanelaPrincipal(Fabrica& fabrica, Banco& banco);

#endif
