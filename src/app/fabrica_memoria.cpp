/**
 * @file fabrica_memoria.cpp
 * @brief Implementacao de FabricaMemoriaBody e FabricaMemoria
 */
#include "fabrica_memoria.h"
#include "banco_impl.h"

FabricaMemoriaBody::FabricaMemoriaBody() : FabricaBaseBody() {}
FabricaMemoriaBody::~FabricaMemoriaBody() {}
Banco* FabricaMemoriaBody::criarBanco() { return new BancoImpl(); }

FabricaMemoria::FabricaMemoria() : FabricaHandle<FabricaMemoriaBody>() {}
FabricaMemoria::FabricaMemoria(const FabricaMemoria& o) : FabricaHandle<FabricaMemoriaBody>(o) {}
FabricaMemoria& FabricaMemoria::operator=(const FabricaMemoria& o) {
    FabricaHandle<FabricaMemoriaBody>::operator=(o);
    return *this;
}
FabricaMemoria::~FabricaMemoria() {}
