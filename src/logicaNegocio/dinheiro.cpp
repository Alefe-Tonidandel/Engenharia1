/**
 * @file dinheiro.cpp
 * @brief Implementacao de DinheiroBody e Dinheiro
 */
#include "dinheiro.h"
#include <cmath>
#include <cstdlib>

// ---- DinheiroBody ----
DinheiroBody::DinheiroBody() : Body(), centavos_(0) {}
DinheiroBody::DinheiroBody(int64_t c) : Body(), centavos_(c) {}
DinheiroBody::~DinheiroBody() {}
int64_t DinheiroBody::centavos() const { return centavos_; }

// ---- Dinheiro (handle) ----
Dinheiro::Dinheiro() : Handle<DinheiroBody>() {}
Dinheiro::Dinheiro(int64_t c) : Handle<DinheiroBody>(new DinheiroBody(c)) {}
Dinheiro::Dinheiro(const Dinheiro& o) : Handle<DinheiroBody>(o) {}
Dinheiro& Dinheiro::operator=(const Dinheiro& o) {
    Handle<DinheiroBody>::operator=(o);
    return *this;
}
Dinheiro::~Dinheiro() {}

Dinheiro Dinheiro::reais(double r) {
    return Dinheiro(static_cast<int64_t>(std::llround(r * 100.0)));
}
Dinheiro Dinheiro::centavosExatos(int64_t c) { return Dinheiro(c); }
int64_t Dinheiro::centavos() const { return pImpl_->centavos(); }
Dinheiro Dinheiro::operator*(int qtd) const { return Dinheiro(centavos() * qtd); }
bool Dinheiro::operator<(const Dinheiro& o) const { return centavos() < o.centavos(); }
bool Dinheiro::operator==(const Dinheiro& o) const { return centavos() == o.centavos(); }

std::ostream& operator<<(std::ostream& os, const Dinheiro& d) {
    int64_t c = d.centavos();
    if (c < 0) { os << "-"; c = -c; }
    os << "R$ " << c / 100 << ',' << (c % 100 < 10 ? "0" : "") << c % 100;
    return os;
}
