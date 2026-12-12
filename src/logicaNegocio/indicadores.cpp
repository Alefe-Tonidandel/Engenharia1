/**
 * @file indicadores.cpp
 * @brief Implementacao de Indicadores
 */
#include "indicadores.h"

Indicadores::Indicadores()
    : totalProdutos_(0), produtosEmRuptura_(0), quantidadeVencida_(0),
      valorVencido_(), valorVendido_(), custoVendido_(), estoqueMedio_() {}

Indicadores::Indicadores(int totalProdutos, int produtosEmRuptura, int quantidadeVencida,
                         const Dinheiro& valorVencido, const Dinheiro& valorVendido,
                         const Dinheiro& custoVendido, const Dinheiro& estoqueMedio)
    : totalProdutos_(totalProdutos), produtosEmRuptura_(produtosEmRuptura),
      quantidadeVencida_(quantidadeVencida), valorVencido_(valorVencido),
      valorVendido_(valorVendido), custoVendido_(custoVendido), estoqueMedio_(estoqueMedio) {}

Indicadores::Indicadores(const Indicadores& o)
    : totalProdutos_(o.totalProdutos_), produtosEmRuptura_(o.produtosEmRuptura_),
      quantidadeVencida_(o.quantidadeVencida_), valorVencido_(o.valorVencido_),
      valorVendido_(o.valorVendido_), custoVendido_(o.custoVendido_),
      estoqueMedio_(o.estoqueMedio_) {}

Indicadores& Indicadores::operator=(const Indicadores& o) {
    if (this != &o) {
        totalProdutos_ = o.totalProdutos_;
        produtosEmRuptura_ = o.produtosEmRuptura_;
        quantidadeVencida_ = o.quantidadeVencida_;
        valorVencido_ = o.valorVencido_;
        valorVendido_ = o.valorVendido_;
        custoVendido_ = o.custoVendido_;
        estoqueMedio_ = o.estoqueMedio_;
    }
    return *this;
}

Indicadores::~Indicadores() {}

int Indicadores::totalProdutos() const { return totalProdutos_; }
int Indicadores::produtosEmRuptura() const { return produtosEmRuptura_; }

double Indicadores::taxaRuptura() const {
    if (totalProdutos_ == 0) return 0.0;
    return (double)produtosEmRuptura_ / totalProdutos_;
}

int Indicadores::quantidadeVencida() const { return quantidadeVencida_; }
const Dinheiro& Indicadores::valorVencido() const { return valorVencido_; }
const Dinheiro& Indicadores::valorVendido() const { return valorVendido_; }
const Dinheiro& Indicadores::custoVendido() const { return custoVendido_; }

Dinheiro Indicadores::lucro() const {
    // conta em centavos (sem erro de arredondamento)
    return Dinheiro::reais((valorVendido_.centavos() - custoVendido_.centavos()) / 100.0);
}

double Indicadores::margem() const {
    if (valorVendido_.centavos() == 0) return 0.0;
    return (double)(valorVendido_.centavos() - custoVendido_.centavos()) / valorVendido_.centavos();
}

const Dinheiro& Indicadores::estoqueMedio() const { return estoqueMedio_; }

double Indicadores::giro() const {
    if (estoqueMedio_.centavos() == 0) return 0.0;
    return (double)custoVendido_.centavos() / estoqueMedio_.centavos();
}
