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
    DataBody();                              // 01/01/1970
    DataBody(int ano, int mes, int dia);
    ~DataBody();

    int ano() const;
    int mes() const;
    int dia() const;
    bool menorQue(const DataBody& o) const;
    bool igual(const DataBody& o) const;

private:
    int ano_, mes_, dia_;
};

/**
 * @brief Data do calendario (handle de DataBody)
 * @details A data e imutavel, entao compartilhar o corpo entre copias
 *          nao muda o comportamento observado.
 */
class LOGICA_API Data : public Handle<DataBody> {
public:
    Data();                              // 01/01/1970
    /**
     * @brief Cria uma data
     * 
     * @param ano Ano(ex.: 2026)
     * @param mes Mes(1 a 12)
     * @param dia Dia do mes
     */
    Data(int ano, int mes, int dia);
    Data(const Data& o);                     // construtor de copia (compartilha o corpo)
    Data& operator=(const Data& o);          // atribuicao (compartilha o corpo)
    ~Data();                                 // destrutor

    int ano() const;
    int mes() const;
    int dia() const;
    bool operator<(const Data& o) const;
    bool operator==(const Data& o) const;
};

LOGICA_API std::ostream& operator<<(std::ostream& os, const Data& d);   // dd/mm/aaaa

/**
 * @brief Data de hoje 
 * @details Classe so com membros estaticos (nao pode ser instanciada),
 *          por isso nao usa Handle/Body.
 */
//permite fixar as datas nos testes
class LOGICA_API Relogio {
public:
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
