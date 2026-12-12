/**
 * @file interface_grafica.cpp
 * @brief Implementacao do criador da janela principal
 */
#include "interface_grafica.h"
#include "controlador_sessao.h"
#include "janela_principal.h"

QMainWindow* novaJanelaPrincipal(Fabrica& fabrica, Banco& banco) {
    ControladorSessao* controlador = new ControladorSessao(fabrica, banco);
    JanelaPrincipal* janela = new JanelaPrincipal(*controlador);
    // a janela passa a ser dona do controlador; ele e o ultimo filho, entao
    // so e destruido depois das telas que o usam
    controlador->setParent(janela);
    return janela;
}
