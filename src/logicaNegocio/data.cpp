/**
 * @file data.cpp
 * @brief Implementacao de Data, DataBody e Relogio
 */
#include "data.h"
#include <ctime>
#include <iomanip>

// ---- DataBody ----
DataBody::DataBody() : Body(), ano_(1970), mes_(1), dia_(1) {}
DataBody::DataBody(int ano, int mes, int dia) : Body(), ano_(ano), mes_(mes), dia_(dia) {}
DataBody::~DataBody() {}

int DataBody::ano() const { return ano_; }
int DataBody::mes() const { return mes_; }
int DataBody::dia() const { return dia_; }

bool DataBody::menorQue(const DataBody& o) const {
    if (ano_ != o.ano_) return ano_ < o.ano_;
    if (mes_ != o.mes_) return mes_ < o.mes_;
    return dia_ < o.dia_;
}
bool DataBody::igual(const DataBody& o) const {
    return ano_ == o.ano_ && mes_ == o.mes_ && dia_ == o.dia_;
}

// ---- Data (handle) ----
Data::Data() : Handle<DataBody>() {}
Data::Data(int ano, int mes, int dia) : Handle<DataBody>(new DataBody(ano, mes, dia)) {}
Data::Data(const Data& o) : Handle<DataBody>(o) {}
Data& Data::operator=(const Data& o) {
    Handle<DataBody>::operator=(o);
    return *this;
}
Data::~Data() {}

int Data::ano() const { return pImpl_->ano(); }
int Data::mes() const { return pImpl_->mes(); }
int Data::dia() const { return pImpl_->dia(); }

bool Data::operator<(const Data& o) const { return pImpl_->menorQue(*o.pImpl_); }
bool Data::operator==(const Data& o) const { return pImpl_->igual(*o.pImpl_); }

std::ostream& operator<<(std::ostream& os, const Data& d) {
    char antes = os.fill('0');
    os << std::setw(2) << d.dia() << '/' << std::setw(2) << d.mes()
       << '/' << d.ano();
    os.fill(antes);
    return os;
}

//Relogio 
static bool fixada_ = false; ///< true depois de Relogio::fixar
static Data dataFixa_;       ///< data devolvida por Relogio::hoje quando fixada

Data Relogio::hoje() {
    if (fixada_) return dataFixa_;
    std::time_t t = std::time(nullptr);
    std::tm* l = std::localtime(&t);
    return Data(l->tm_year + 1900, l->tm_mon + 1, l->tm_mday);
}
void Relogio::fixar(const Data& d) { dataFixa_ = d; fixada_ = true; }
