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
    DinheiroBody(); ///< R$ 0,00
    /// @param centavos valor em centavos
    explicit DinheiroBody(int64_t centavos);
    ~DinheiroBody(); ///< destrutor
    /// @return valor em centavos
    int64_t centavos() const;

private:
    int64_t centavos_; ///< valor em centavos
};

/**
 * @brief Valor guardado em centavos (handle de DinheiroBody)
 * @details Usa inteiro para evitar erro de arredondamento do double.
 *          O valor e imutavel, entao as copias podem compartilhar o corpo.
 */
class LOGICA_API Dinheiro : public Handle<DinheiroBody> {
public:
    Dinheiro(); ///< R$ 0,00
    /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o valor copiado
     */
    Dinheiro(const Dinheiro& o);
    /**
     * @brief Atribuicao (compartilha o corpo)
     * @param o valor atribuido
     * @return este valor
     */
    Dinheiro& operator=(const Dinheiro& o);
    ~Dinheiro(); ///< destrutor
    /**
     * @brief Cria um valor a partir de reais 
     * 
     * @param r Valor em reais (ex.: 11.20)
     * @return Dinheiro equivalente em centavos (1120)
     */
    static Dinheiro reais(double r);
    /**
     * @brief Cria um valor a partir de centavos, sem passar por double
     * @param centavos valor em centavos (ex.: 1120 = R$ 11,20)
     * @return o valor
     */
    static Dinheiro centavosExatos(int64_t centavos);
    /// @return valor em centavos
    int64_t centavos() const;
    /**
     * @brief Multiplica pelo numero de unidades
     * @param qtd quantidade
     * @return valor x qtd
     */
    Dinheiro operator*(int qtd) const;
    /**
     * @brief Compara valores
     * @param o outro valor
     * @return true se este valor for menor que o
     */
    bool operator<(const Dinheiro& o) const;
    /**
     * @brief Igualdade
     * @param o outro valor
     * @return true se os centavos forem iguais
     */
    bool operator==(const Dinheiro& o) const;

private:
    /// @param centavos valor em centavos
    explicit Dinheiro(int64_t centavos);
};

/**
 * @brief Escreve o valor no formato R$ 22,40
 * @param os fluxo de saida
 * @param d  valor
 * @return o proprio fluxo
 */
LOGICA_API std::ostream& operator<<(std::ostream& os, const Dinheiro& d);

#endif
