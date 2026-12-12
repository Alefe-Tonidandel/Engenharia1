/**
 * @file servico_estoque_impl.h
 * @brief ServicoEstoqueBody (corpo) e ServicoEstoqueGenerico (handle),
 *        parametrizados pelas regras de negocio (inversao de controle)
 */
#ifndef SERVICO_ESTOQUE_IMPL_H
#define SERVICO_ESTOQUE_IMPL_H

#include <algorithm>
#include <vector>
#include "logica_global.h"
#include "sessao.h"
#include "banco.h"
#include "servico_estoque.h"
#include "handle_body.h"
#include "regras_negocio.h"
#include "regras_estoque.h"
#include "catalogo_impl.h"

/**
 * @brief Corpo do servico de estoque: fluxo de entrada, venda e consulta
 * @tparam Regras classe de regras (ex.: RegrasPadrao): permissoes por perfil
 *                e ordem de baixa dos lotes
 * @details Guarda ponteiros NAO-proprietarios para a Sessao e o Banco.
 */
template <class Regras>
class ServicoEstoqueBody : public Body {
public:
    ServicoEstoqueBody();                                  ///< sem sessao: tudo e negado
    /**
     * @brief Recebe as dependencias (injecao pelo construtor)
     * @param sessao sessao do usuario (nao e copiada: deve durar mais que o servico)
     * @param banco  repositorio usado nas operacoes
     */
    ServicoEstoqueBody(const Sessao& sessao, Banco& banco);
    ~ServicoEstoqueBody();                                 ///< destrutor

    /// @copydoc ServicoEstoque::registrarEntrada
    Resultado<const LoteEstoque*> registrarEntrada(const std::string& codigo, int quantidade, const Data& validade);
    /// @copydoc ServicoEstoque::registrarVenda
    Resultado<const Venda*> registrarVenda(const std::string& codigo, int quantidade);
    /// @copydoc ServicoEstoque::consultarEstoque
    Resultado<std::vector<ItemEstoque> > consultarEstoque(const FiltroEstoque& filtro);
    /// @copydoc ServicoEstoque::consultarCatalogo
    Resultado<std::shared_ptr<const ComponenteCatalogo> > consultarCatalogo(const FiltroEstoque& filtro);
    /// @copydoc ServicoEstoque::podeRegistrarEntrada
    bool podeRegistrarEntrada() const;
    /// @copydoc ServicoEstoque::podeRegistrarVenda
    bool podeRegistrarVenda() const;
    /// @copydoc ServicoEstoque::podeConsultarEstoque
    bool podeConsultarEstoque() const;
    /// @copydoc ServicoEstoque::consultaExigeUnidade
    bool consultaExigeUnidade() const;
    /// @copydoc ServicoEstoque::consultarIndicadores
    Resultado<Indicadores> consultarIndicadores(const FiltroIndicadores& filtro);
    /// @copydoc ServicoEstoque::podeVerIndicadores
    bool podeVerIndicadores() const;

private:
    /**
     * @brief Perfil do usuario da sessao
     * @param p [saida] perfil
     * @return false se nao houver sessao
     */
    bool perfil(Perfil& p) const;

    /**
     * @brief Decide qual unidade o usuario da sessao pode consultar
     * @param filtro    filtro recebido
     * @param idUnidade [saida] unidade a consultar
     * @param mensagem  [saida] mensagem de erro
     * @return Erro::Nenhum se a consulta e permitida
     */
    Erro unidadeConsultada(const FiltroEstoque& filtro, int& idUnidade, std::string& mensagem) const;

    const Sessao* sessao_; ///< sessao do usuario (nao-proprietario)
    Banco*        banco_;  ///< repositorio
};

/**
 * @brief Implementacao concreta de ServicoEstoque (handle de ServicoEstoqueBody)
 * @tparam Regras classe de regras de negocio
 */
template <class Regras>
class ServicoEstoqueGenerico : public ServicoEstoque,
                               public Handle<ServicoEstoqueBody<Regras> > {
public:
    ServicoEstoqueGenerico();                                     ///< sem sessao
    /**
     * @brief Recebe as dependencias (injecao pelo construtor)
     * @param sessao sessao do usuario (nao e copiada: deve durar mais que o servico)
     * @param banco  repositorio usado nas operacoes
     */
    ServicoEstoqueGenerico(const Sessao& sessao, Banco& banco);
    /**
     * @brief Construtor de copia (compartilha o corpo)
     * @param o servico copiado
     */
    ServicoEstoqueGenerico(const ServicoEstoqueGenerico& o);
    /**
     * @brief Atribuicao (compartilha o corpo)
     * @param o servico atribuido
     * @return este servico
     */
    ServicoEstoqueGenerico& operator=(const ServicoEstoqueGenerico& o);
    ~ServicoEstoqueGenerico();                                    ///< destrutor

    Resultado<const LoteEstoque*> registrarEntrada(const std::string& codigo, int quantidade, const Data& validade) override;
    Resultado<const Venda*> registrarVenda(const std::string& codigo, int quantidade) override;
    Resultado<std::vector<ItemEstoque> > consultarEstoque(const FiltroEstoque& filtro) override;
    Resultado<std::shared_ptr<const ComponenteCatalogo> > consultarCatalogo(const FiltroEstoque& filtro) override;
    bool podeRegistrarEntrada() const override;
    bool podeRegistrarVenda() const override;
    bool podeConsultarEstoque() const override;
    bool consultaExigeUnidade() const override;
    Resultado<Indicadores> consultarIndicadores(const FiltroIndicadores& filtro) override;
    bool podeVerIndicadores() const override;
};

// ======================= implementacao do template =======================

template <class Regras>
ServicoEstoqueBody<Regras>::ServicoEstoqueBody() : Body(), sessao_(nullptr), banco_(nullptr) {}

template <class Regras>
ServicoEstoqueBody<Regras>::ServicoEstoqueBody(const Sessao& sessao, Banco& banco)
    : Body(), sessao_(&sessao), banco_(&banco) {}

template <class Regras>
ServicoEstoqueBody<Regras>::~ServicoEstoqueBody() {}

template <class Regras>
Resultado<const LoteEstoque*>
ServicoEstoqueBody<Regras>::registrarEntrada(const std::string& codigo,
                                             int quantidade, const Data& validade) {
    typedef Resultado<const LoteEstoque*> Res;
    if (!sessao_ || !banco_)
        return Res::falha(Erro::AcessoNegado, "Sem sessao");
    const Usuario& eu = sessao_->usuario();
    if (!Regras::podeRegistrarEntrada(eu.perfil()))
        return Res::falha(Erro::AcessoNegado, "Perfil sem permissao para registrar entrada");
    if (quantidade <= 0)
        return Res::falha(Erro::QuantidadeInvalida, "Quantidade deve ser maior que zero");
    if (!banco_->buscarProduto(codigo))
        return Res::falha(Erro::NaoEncontrado, "Produto inexistente");
    Data hoje = Relogio::hoje();
    if (validade < hoje)
        return Res::falha(Erro::ValidadeVencida, "Validade ja passou");

    try {
        const LoteEstoque& l = banco_->adicionarLote(eu.idUnidade(), codigo, quantidade,
                                                     hoje, validade);
        return Res::sucesso(&l);
    } catch (const ErroPersistencia& e) {
        return Res::falha(Erro::FalhaPersistencia, e.what());
    }
}

template <class Regras>
Resultado<const Venda*>
ServicoEstoqueBody<Regras>::registrarVenda(const std::string& codigo, int quantidade) {
    typedef Resultado<const Venda*> Res;
    if (!sessao_ || !banco_)
        return Res::falha(Erro::AcessoNegado, "Sem sessao");
    const Usuario& eu = sessao_->usuario();
    if (!Regras::podeRegistrarVenda(eu.perfil()))
        return Res::falha(Erro::AcessoNegado, "Perfil sem permissao para registrar venda");
    if (quantidade <= 0)
        return Res::falha(Erro::QuantidadeInvalida, "Quantidade deve ser maior que zero");
    const Produto* p = banco_->buscarProduto(codigo);
    if (!p)
        return Res::falha(Erro::NaoEncontrado, "Produto inexistente");
    if (!p->temPreco())
        return Res::falha(Erro::ProdutoSemPreco, "Produto sem preco");

    Data hoje = Relogio::hoje();
    if (quantidade > RegrasEstoque::saldoValido(*banco_, eu.idUnidade(), codigo, hoje))
        return Res::falha(Erro::EstoqueInsuficiente, "Estoque valido insuficiente");

    // lotes validos da unidade, na ordem de baixa definida pelas Regras
    std::vector<LoteEstoque*> candidatos;
    for (int i = 0; i < banco_->quantidadeLotes(); ++i) {
        LoteEstoque& l = banco_->lote(i);
        if (l.idUnidade() == eu.idUnidade() && l.codigoProduto() == codigo
            && l.saldo() > 0 && !l.vencido(hoje))
            candidatos.push_back(&l);
    }
    std::stable_sort(candidatos.begin(), candidatos.end(),
                     [](const LoteEstoque* a, const LoteEstoque* b) {
                         return Regras::saiAntes(*a, *b);
                     });

    Dinheiro total = p->preco() * quantidade;
    // baixas e registro da venda sao gravados juntos (ou nada e gravado)
    try {
        banco_->iniciarTransacao();
        int falta = quantidade;
        for (size_t i = 0; i < candidatos.size() && falta > 0; ++i) {
            int tira = std::min(falta, candidatos[i]->saldo());
            candidatos[i]->baixar(tira);
            banco_->atualizarLote(*candidatos[i]);
            falta -= tira;
        }
        const Venda& v = banco_->adicionarVenda(eu.idUnidade(), codigo, quantidade,
                                                total, hoje, eu.id());
        banco_->confirmarTransacao();
        return Res::sucesso(&v);
    } catch (const ErroPersistencia& e) {
        banco_->desfazerTransacao();
        return Res::falha(Erro::FalhaPersistencia, e.what());
    }
}

template <class Regras>
Erro ServicoEstoqueBody<Regras>::unidadeConsultada(const FiltroEstoque& filtro, int& idUnidade,
                                                   std::string& mensagem) const {
    if (!sessao_ || !banco_) { mensagem = "Sem sessao"; return Erro::AcessoNegado; }
    const Usuario& eu = sessao_->usuario();
    if (Regras::consultaSoPropriaUnidade(eu.perfil())) {
        if (filtro.idUnidade.has_value() && *filtro.idUnidade != eu.idUnidade()) {
            mensagem = "Consulta restrita a propria unidade";
            return Erro::AcessoNegado;
        }
        idUnidade = eu.idUnidade();
        return Erro::Nenhum;
    }
    if (Regras::consultaQualquerUnidade(eu.perfil())) {
        if (!filtro.idUnidade.has_value()) {
            mensagem = "Informe a unidade a consultar";
            return Erro::UnidadeNaoInformada;
        }
        idUnidade = *filtro.idUnidade;
        return Erro::Nenhum;
    }
    mensagem = "Perfil sem permissao para consultar estoque";
    return Erro::AcessoNegado;
}

template <class Regras>
Resultado<std::vector<ItemEstoque> >
ServicoEstoqueBody<Regras>::consultarEstoque(const FiltroEstoque& filtro) {
    typedef Resultado<std::vector<ItemEstoque> > Res;
    int idUnidade = 0;
    std::string mensagem;
    Erro erro = unidadeConsultada(filtro, idUnidade, mensagem);
    if (erro != Erro::Nenhum)
        return Res::falha(erro, mensagem);

    Data hoje = Relogio::hoje();
    std::vector<ItemEstoque> itens;
    for (int i = 0; i < banco_->quantidadeProdutos(); ++i) {
        const Produto& p = banco_->produto(i);
        if (!filtro.categoria.empty() && p.categoria() != filtro.categoria)
            continue;

        int valida = 0, vencida = 0;
        bool temValidade = false;
        Data proxima;
        for (int j = 0; j < banco_->quantidadeLotes(); ++j) {
            const LoteEstoque& l = banco_->lote(j);
            if (l.idUnidade() != idUnidade || l.codigoProduto() != p.codigo()
                || l.saldo() <= 0)
                continue;
            if (l.vencido(hoje)) {
                vencida += l.saldo();
            } else {
                valida += l.saldo();
                if (!temValidade || l.validade() < proxima) {
                    proxima = l.validade();
                    temValidade = true;
                }
            }
        }
        itens.push_back(ItemEstoque(p.codigo(), p.nome(), valida, vencida,
                                    p.estoqueMinimo(), temValidade, proxima));
    }
    return Res::sucesso(itens);
}

template <class Regras>
Resultado<std::shared_ptr<const ComponenteCatalogo> >
ServicoEstoqueBody<Regras>::consultarCatalogo(const FiltroEstoque& filtro) {
    typedef Resultado<std::shared_ptr<const ComponenteCatalogo> > Res;
    Resultado<std::vector<ItemEstoque> > itens = consultarEstoque(filtro);
    if (!itens.ok())
        return Res::falha(itens.erro, itens.mensagem);

    int idUnidade = 0;
    std::string mensagem;
    unidadeConsultada(filtro, idUnidade, mensagem);   // ja validado acima
    std::shared_ptr<CategoriaCatalogo> raiz =
        std::make_shared<CategoriaCatalogo>("Unidade " + std::to_string(idUnidade));

    for (size_t i = 0; i < itens.valor.size(); ++i) {
        const ItemEstoque& item = itens.valor[i];
        const Produto* p = banco_->buscarProduto(item.codigoProduto());
        // desce (ou cria) uma categoria para cada parte de "A/B/C"
        CategoriaCatalogo* categoria = raiz.get();
        const std::string& caminho = p->categoria();
        size_t inicio = 0;
        while (inicio <= caminho.size()) {
            size_t barra = caminho.find('/', inicio);
            if (barra == std::string::npos) barra = caminho.size();
            if (barra > inicio)
                categoria = &categoria->subcategoria(caminho.substr(inicio, barra - inicio));
            inicio = barra + 1;
        }
        categoria->adicionar(std::unique_ptr<ComponenteCatalogo>(
            new ItemCatalogo(item, p->custo())));
    }
    return Res::sucesso(std::shared_ptr<const ComponenteCatalogo>(raiz));
}

template <class Regras>
Resultado<Indicadores>
ServicoEstoqueBody<Regras>::consultarIndicadores(const FiltroIndicadores& filtro) {
    typedef Resultado<Indicadores> Res;
    if (!sessao_ || !banco_)
        return Res::falha(Erro::AcessoNegado, "Sem sessao");

    // quem pode ver e de qual unidade
    const Usuario& eu = sessao_->usuario();
    if (!Regras::podeVerIndicadores(eu.perfil()))
        return Res::falha(Erro::AcessoNegado, "Perfil sem permissao para ver indicadores");
    int idUnidade = eu.idUnidade();
    if (Regras::consultaQualquerUnidade(eu.perfil())) {
        if (!filtro.idUnidade.has_value())
            return Res::falha(Erro::UnidadeNaoInformada, "Informe a unidade");
        idUnidade = *filtro.idUnidade;
    } else if (filtro.idUnidade.has_value() && *filtro.idUnidade != eu.idUnidade()) {
        return Res::falha(Erro::AcessoNegado, "Indicadores restritos a propria unidade");
    }
    if (filtro.fim < filtro.inicio)
        return Res::falha(Erro::PeriodoInvalido, "O fim do periodo e antes do inicio");

    Data hoje = Relogio::hoje();
    int ruptura = 0, vencida = 0;
    long long valorVencido = 0, estoqueFinal = 0, entradas = 0;   // centavos, a custo
    long long vendido = 0, custoVendido = 0;                      // centavos
    for (int i = 0; i < banco_->quantidadeProdutos(); ++i) {
        const Produto& p = banco_->produto(i);
        long long custo = p.custo().centavos();
        int valida = 0;

        // lotes da unidade: estoque valido, vencidos, estoque de hoje e entradas
        for (int j = 0; j < banco_->quantidadeLotes(); ++j) {
            const LoteEstoque& l = banco_->lote(j);
            if (l.idUnidade() != idUnidade || l.codigoProduto() != p.codigo())
                continue;
            if (l.vencido(hoje)) {
                vencida += l.saldo();
                valorVencido += l.saldo() * custo;
            } else {
                valida += l.saldo();
            }
            estoqueFinal += l.saldo() * custo;
            if (!(l.dataEntrada() < filtro.inicio) && !(filtro.fim < l.dataEntrada()))
                entradas += l.quantidadeInicial() * custo;
        }
        if (valida == 0)
            ++ruptura;

        // vendas do periodo: valor vendido e custo do que foi vendido
        for (int j = 0; j < banco_->quantidadeVendas(); ++j) {
            const Venda& v = banco_->venda(j);
            if (v.idUnidade() != idUnidade || v.codigoProduto() != p.codigo()
                || v.data() < filtro.inicio || filtro.fim < v.data())
                continue;
            vendido += v.valorTotal().centavos();
            custoVendido += v.quantidade() * custo;
        }
    }

    // Estoque no inicio do periodo = o de hoje + o que saiu (vendido) - o que entrou;
    // o valor medio e a media entre o do inicio e o de hoje (a preco de custo).
    long long estoqueInicial = estoqueFinal + custoVendido - entradas;
    if (estoqueInicial < 0) estoqueInicial = 0;
    long long estoqueMedio = (estoqueInicial + estoqueFinal) / 2;

    return Res::sucesso(Indicadores(banco_->quantidadeProdutos(), ruptura, vencida,
                                    Dinheiro::reais(valorVencido / 100.0),
                                    Dinheiro::reais(vendido / 100.0),
                                    Dinheiro::reais(custoVendido / 100.0),
                                    Dinheiro::reais(estoqueMedio / 100.0)));
}

template <class Regras>
bool ServicoEstoqueBody<Regras>::podeVerIndicadores() const {
    Perfil p;
    return perfil(p) && Regras::podeVerIndicadores(p);
}

template <class Regras>
bool ServicoEstoqueBody<Regras>::perfil(Perfil& p) const {
    if (!sessao_ || !banco_) return false;
    p = sessao_->usuario().perfil();
    return true;
}

template <class Regras>
bool ServicoEstoqueBody<Regras>::podeRegistrarEntrada() const {
    Perfil p;
    return perfil(p) && Regras::podeRegistrarEntrada(p);
}

template <class Regras>
bool ServicoEstoqueBody<Regras>::podeRegistrarVenda() const {
    Perfil p;
    return perfil(p) && Regras::podeRegistrarVenda(p);
}

template <class Regras>
bool ServicoEstoqueBody<Regras>::podeConsultarEstoque() const {
    Perfil p;
    return perfil(p) && (Regras::consultaSoPropriaUnidade(p) || Regras::consultaQualquerUnidade(p));
}

template <class Regras>
bool ServicoEstoqueBody<Regras>::consultaExigeUnidade() const {
    Perfil p;
    return perfil(p) && Regras::consultaQualquerUnidade(p);
}

template <class Regras>
ServicoEstoqueGenerico<Regras>::ServicoEstoqueGenerico()
    : ServicoEstoque(), Handle<ServicoEstoqueBody<Regras> >() {}

template <class Regras>
ServicoEstoqueGenerico<Regras>::ServicoEstoqueGenerico(const Sessao& sessao, Banco& banco)
    : ServicoEstoque(),
      Handle<ServicoEstoqueBody<Regras> >(new ServicoEstoqueBody<Regras>(sessao, banco)) {}

template <class Regras>
ServicoEstoqueGenerico<Regras>::ServicoEstoqueGenerico(const ServicoEstoqueGenerico& o)
    : ServicoEstoque(), Handle<ServicoEstoqueBody<Regras> >(o) {}

template <class Regras>
ServicoEstoqueGenerico<Regras>&
ServicoEstoqueGenerico<Regras>::operator=(const ServicoEstoqueGenerico& o) {
    Handle<ServicoEstoqueBody<Regras> >::operator=(o);
    return *this;
}

template <class Regras>
ServicoEstoqueGenerico<Regras>::~ServicoEstoqueGenerico() {}

template <class Regras>
Resultado<const LoteEstoque*>
ServicoEstoqueGenerico<Regras>::registrarEntrada(const std::string& codigo, int quantidade,
                                                 const Data& validade) {
    return this->pImpl_->registrarEntrada(codigo, quantidade, validade);
}

template <class Regras>
Resultado<const Venda*>
ServicoEstoqueGenerico<Regras>::registrarVenda(const std::string& codigo, int quantidade) {
    return this->pImpl_->registrarVenda(codigo, quantidade);
}

template <class Regras>
Resultado<std::vector<ItemEstoque> >
ServicoEstoqueGenerico<Regras>::consultarEstoque(const FiltroEstoque& filtro) {
    return this->pImpl_->consultarEstoque(filtro);
}

template <class Regras>
Resultado<std::shared_ptr<const ComponenteCatalogo> >
ServicoEstoqueGenerico<Regras>::consultarCatalogo(const FiltroEstoque& filtro) {
    return this->pImpl_->consultarCatalogo(filtro);
}

template <class Regras>
bool ServicoEstoqueGenerico<Regras>::podeRegistrarEntrada() const {
    return this->pImpl_->podeRegistrarEntrada();
}

template <class Regras>
bool ServicoEstoqueGenerico<Regras>::podeRegistrarVenda() const {
    return this->pImpl_->podeRegistrarVenda();
}

template <class Regras>
bool ServicoEstoqueGenerico<Regras>::podeConsultarEstoque() const {
    return this->pImpl_->podeConsultarEstoque();
}

template <class Regras>
bool ServicoEstoqueGenerico<Regras>::consultaExigeUnidade() const {
    return this->pImpl_->consultaExigeUnidade();
}

template <class Regras>
Resultado<Indicadores>
ServicoEstoqueGenerico<Regras>::consultarIndicadores(const FiltroIndicadores& filtro) {
    return this->pImpl_->consultarIndicadores(filtro);
}

template <class Regras>
bool ServicoEstoqueGenerico<Regras>::podeVerIndicadores() const {
    return this->pImpl_->podeVerIndicadores();
}

/// @cond INTERNO
// As regras padrao sao instanciadas uma unica vez, dentro da DLL
// (servico_estoque_impl.cpp); os outros componentes importam de la.
extern template class LOGICA_API ServicoEstoqueBody<RegrasPadrao>;
extern template class LOGICA_API ServicoEstoqueGenerico<RegrasPadrao>;
/// @endcond

/// Servico de estoque com as regras padrao da rede
typedef ServicoEstoqueGenerico<RegrasPadrao> ServicoEstoqueImpl;

#endif
