/**
 * @file data.h
 * @brief Declaração das classes Data (handle), DataBody (corpo) e Relogio
 */
#ifndef DATA_H
#define DATA_H

#include <string>
#include <iostream>
#include "handle_body.h"

/**
 * @brief Corpo da Data: guarda ano, mes e dia
 */
class LOGICA_API DataBody : public Body {
public:
    DataBody(); ///< 01/01/1970
    /**
     * @brief Cria o corpo com a data
     * @param ano ano (ex.: 2026)
     * @param mes mes (1 a 12)
     * @param dia dia do mes
     */
    DataBody(int ano, int mes, int dia);
    ~DataBody(); ///< destrutor

    /// @return ano
    int ano() const;
    /// @return mes (1 a 12)
    int mes() const;
    /// @return dia do mes
    int dia() const;
    /**
     * @brief Compara com outra data
     * @param o outra data
     * @return true se esta data vem antes de o
     */
    bool menorQue(const DataBody& o) const;
    /**
     * @brief Compara com outra data
     * @param o outra data
     * @return true se as duas datas forem o mesmo dia
     */
    bool igual(const DataBody& o) const;

private:
    int ano_; ///< ano
    int mes_; ///< mes
    int dia_; ///< dia
};

/**
 * @brief Data do calendario (handle de DataBody)
 * @details A data e imutavel, entao compartilhar o corpo entre copias
 *          nao muda o comportamento observado.
 */
class LOGICA_API Data : public Handle<DataBody> {
public:
    Data(); ///< 01/01/1970
    /**
     * @brief Cria uma data
     * 
     * @param ano Ano(ex.: 2026)
     * @param mes Mes(1 a 12)
     * @param dia Dia do mes
     */
    Data(int ano, int mes, int dia);
    /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o data copiada
     */
    Data(const Data& o);
    /**
     * @brief Atribuicao (compartilha o corpo)
     * @param o data atribuida
     * @return esta data
     */
    Data& operator=(const Data& o);
    ~Data(); ///< destrutor

    /// @return ano
    int ano() const;
    /// @return mes (1 a 12)
    int mes() const;
    /// @return dia do mes
    int dia() const;
    /**
     * @brief Ordem cronologica
     * @param o outra data
     * @return true se esta data vem antes de o
     */
    bool operator<(const Data& o) const;
    /**
     * @brief Igualdade
     * @param o outra data
     * @return true se for o mesmo dia
     */
    bool operator==(const Data& o) const;
};

/**
 * @brief Escreve a data no formato dd/mm/aaaa
 * @param os fluxo de saida
 * @param d  data
 * @return o proprio fluxo
 */
LOGICA_API std::ostream& operator<<(std::ostream& os, const Data& d);

/**
 * @brief Data de hoje, que os testes podem fixar
 * @details Classe so com membros estaticos (nao pode ser instanciada),
 *          por isso nao usa Handle/Body.
 */
class LOGICA_API Relogio {
public:
    /// @return a data fixada com fixar(), ou a data do sistema
    static Data hoje();
    /**
     * @brief Fixar a data retornada por hoje()
     * 
     * @param d Data que passa a ser considerada "hoje"
     */
    static void fixar(const Data& d);
private:
    Relogio();
};

#endif
