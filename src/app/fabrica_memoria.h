/**
 * @file fabrica_memoria.h
 * @brief Familia em memoria da Abstract Factory: FabricaMemoriaBody e FabricaMemoria
 */
#ifndef FABRICA_MEMORIA_H
#define FABRICA_MEMORIA_H

#include "fabrica_base.h"

/**
 * @brief Corpo da familia em memoria: criarBanco() devolve um BancoImpl
 */
class FabricaMemoriaBody : public FabricaBaseBody {
public:
    FabricaMemoriaBody();            ///< construtor
    ~FabricaMemoriaBody() override;  ///< destrutor
    /// @return novo BancoImpl vazio
    Banco* criarBanco() override;
};

/**
 * @brief Fabrica concreta da familia em memoria (nada e gravado em disco)
 * @details Usada nos testes e quando nao ha arquivo de banco.
 */
class FabricaMemoria : public FabricaHandle<FabricaMemoriaBody> {
public:
    FabricaMemoria();                                   ///< construtor
    /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o fabrica copiada
     */
    FabricaMemoria(const FabricaMemoria& o);
    /**
     * @brief Atribuicao (compartilha o corpo)
     * @param o fabrica atribuida
     * @return esta fabrica
     */
    FabricaMemoria& operator=(const FabricaMemoria& o);
    ~FabricaMemoria() override;                         ///< destrutor
};

#endif
