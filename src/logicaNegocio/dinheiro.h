/**
 * @file dinheiro.h
 * @brief Declaracao das classes Dinheiro (handle) e DinheiroBody (corpo), valores em centavos
 */
#ifndef DINHEIRO_H
#define DINHEIRO_H

#include <cstdint>
#include <iostream>
#include "handle_body.h"

/**
 * @brief Corpo do Dinheiro: guarda o valor em centavos
 */
class LOGICA_API DinheiroBody : public Body {
public:
    DinheiroBody();                       // R$ 0,00
    explicit DinheiroBody(int64_t centavos);
    ~DinheiroBody();
    int64_t centavos() const;

private:
    int64_t centavos_;
};

// Valor em centavos (inteiro): sem erro de arredondamento do double.
/**
 * @brief Valor guardado em centavos (handle de DinheiroBody)
 * @details Usa inteiro para evitar erro de arredondamento do double.
 *          O valor e imutavel, entao as copias podem compartilhar o corpo.
 */
class LOGICA_API Dinheiro : public Handle<DinheiroBody> {
public:
    Dinheiro();                                   // R$ 0,00
    Dinheiro(const Dinheiro& o);
    Dinheiro& operator=(const Dinheiro& o);
    ~Dinheiro();
    /**
     * @brief Cria um valor a partir de reais 
     * 
     * @param r Valor em reais (ex.: 11.20)
     * @return Dinheiro equivalente em centavos (1120)
     */
    static Dinheiro reais(double r);              // reais(11.20) -> 1120 centavos
    /**
     * @brief Cria um valor a partir de centavos, sem passar por double
     * @param centavos valor em centavos (ex.: 1120 = R$ 11,20)
     */
    static Dinheiro centavosExatos(int64_t centavos);
    int64_t centavos() const;
    Dinheiro operator*(int qtd) const;
    bool operator<(const Dinheiro& o) const;
    bool operator==(const Dinheiro& o) const;

private:
    explicit Dinheiro(int64_t centavos);
};

LOGICA_API std::ostream& operator<<(std::ostream& os, const Dinheiro& d);   // R$ 22,40

#endif
