/**
 * @file aplicacao.cpp
 * @brief Funcoes publicas de aplicacao.dll que criam as fabricas concretas
 */
#include "aplicacao.h"
#include "fabrica_sqlite.h"
#include "fabrica_memoria.h"

Fabrica* novaFabricaSQLite(const std::string& arquivo) {
    return new FabricaSQLite(arquivo);
}

Fabrica* novaFabricaMemoria() {
    return new FabricaMemoria();
}
