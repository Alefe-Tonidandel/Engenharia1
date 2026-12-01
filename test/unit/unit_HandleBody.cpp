/**
 * @file unit_HandleBody.cpp
 * @brief Testes unitarios do template Handle/Body (Sprint 8)
 *
 * Parte 1: responde "como aplicar a template a interface System?". O
 * SystemHandle abaixo e equivalente ao SistemaImpl.h do professor, mas
 * escrito com o template de handle_body.h:
 *     class SystemBody   : public Body                         (estado + logica)
 *     class SystemHandle : public System, public Handle<SystemBody>   (delega)
 * Os testes repetem o roteiro do main.cpp (s3 = s4, s3 = s3, com e sem chaves)
 * usando os contadores numHandleCreated/Deleted e numBodyCreated/Deleted.
 *
 * Parte 2: confere o mesmo comportamento nas classes do Bom-Preco.
 */
#include <cassert>
#include <string>
#include <vector>
#include "unit_HandleBody.h"
#include "../../src/handle_body.h"
#include "../../src/banco_impl.h"
#include "../../src/sessao_impl.h"
#include "../../src/servico_cadastros_impl.h"
#include "../../src/servico_estoque_impl.h"
#include "../../src/item_estoque.h"
#include "../../src/fabrica_impl.h"

// ================= contadores =================
struct Contagem {
    int handlesCriados, handlesApagados, corposCriados, corposApagados;
};
static Contagem agora() {
    Contagem c = {numHandleCreated, numHandleDeleted, numBodyCreated, numBodyDeleted};
    return c;
}
static Contagem diferenca(const Contagem& antes) {
    Contagem d = agora();
    d.handlesCriados  -= antes.handlesCriados;
    d.handlesApagados -= antes.handlesApagados;
    d.corposCriados   -= antes.corposCriados;
    d.corposApagados  -= antes.corposApagados;
    return d;
}
// tudo que foi criado no intervalo tambem foi destruido
static bool balanceado(const Contagem& antes) {
    Contagem d = diferenca(antes);
    return d.handlesCriados == d.handlesApagados && d.corposCriados == d.corposApagados;
}

// ================= Parte 1: interface System do professor =================
class System {
public:
    virtual ~System() {}
    virtual double getValue(void) const = 0;
    virtual std::string getName(void) const = 0;
};

class SystemBody : public Body {
public:
    SystemBody() : Body(), id_(), value_(0) {}
    SystemBody(const std::string& n, double v) : Body(), id_(n), value_(v) {}
    double getValue(void) const { return value_; }
    std::string getName(void) const { return id_; }
    void setValue(double v) { value_ = v; }
    void setName(const std::string& n) { id_ = n; }
private:
    std::string id_;
    double value_;
};

class SystemHandle : public System, public Handle<SystemBody> {
public:
    SystemHandle() : System(), Handle<SystemBody>() {}
    SystemHandle(const std::string& id, double val)
        : System(), Handle<SystemBody>(new SystemBody(id, val)) {}
    SystemHandle(const SystemHandle& o) : System(), Handle<SystemBody>(o) {}
    SystemHandle& operator=(const SystemHandle& o) {
        Handle<SystemBody>::operator=(o);
        return *this;
    }
    ~SystemHandle() {}

    double getValue(void) const override { return pImpl_->getValue(); }
    std::string getName(void) const override { return pImpl_->getName(); }
    void setValue(double v) { pImpl_->setValue(v); }
    void setName(const std::string& n) { pImpl_->setName(n); }
};

void unit_HandleBody_System_construtor(void) {
    Contagem antes = agora();
    SystemHandle vazio;                              // construtor padrao do template
    SystemHandle s("populacao", 10.0);               // construtor com corpo parametrizado
    Contagem d = diferenca(antes);
    assert(d.handlesCriados == 2 && d.corposCriados == 2);
    assert(d.handlesApagados == 0 && d.corposApagados == 0);
    assert(vazio.refCount() == 1 && s.refCount() == 1);
    assert(vazio.getName().empty() && vazio.getValue() == 0.0);
    assert(s.getName() == "populacao" && s.getValue() == 10.0);
}

void unit_HandleBody_System_copyConstrutor(void) {
    SystemHandle s("populacao", 10.0);
    Contagem antes = agora();
    SystemHandle copia(s);
    Contagem d = diferenca(antes);
    assert(d.handlesCriados == 1 && d.corposCriados == 0);   // so um handle novo
    assert(s.refCount() == 2 && copia.refCount() == 2);
    copia.setName("Teste");                          // altera o corpo compartilhado
    assert(s.getName() == "Teste");
}

void unit_HandleBody_System_operatorAtribuicao(void) {
    SystemHandle s3("tiago", 7), s4("antonio", 8);
    Contagem antes = agora();
    s3 = s4;                                         // o corpo "tiago" fica sem handle
    Contagem d = diferenca(antes);
    assert(d.handlesCriados == 0 && d.handlesApagados == 0);
    assert(d.corposCriados == 0 && d.corposApagados == 1);
    assert(s3.getName() == "antonio" && s4.getName() == "antonio");
    assert(s3.refCount() == 2 && s4.refCount() == 2);
    s4.setValue(9);
    assert(s3.getValue() == 9);
}

void unit_HandleBody_System_autoAtribuicao(void) {
    SystemHandle s3("tiago", 7);
    Contagem antes = agora();
    SystemHandle& ref = s3;
    s3 = ref;                                        // s3 = s3: nada muda
    Contagem d = diferenca(antes);
    assert(d.corposApagados == 0 && d.corposCriados == 0);
    assert(s3.refCount() == 1 && s3.getName() == "tiago");
}

void unit_HandleBody_System_destrutor(void) {
    Contagem antes = agora();
    SystemHandle* s = new SystemHandle("populacao", 10.0);
    {
        SystemHandle copia(*s);
        assert(s->refCount() == 2);
    }                                                // copia morre, corpo continua
    assert(s->refCount() == 1 && diferenca(antes).corposApagados == 0);
    System* comoInterface = s;
    delete comoInterface;                            // destrutor virtual pela interface
    assert(balanceado(antes));
}

void unit_HandleBody_System_main(void) {
    // roteiro do main.cpp: "Faca o teste COM e SEM as chaves abaixo"
    Contagem antes = agora();
    {
        SystemHandle s3("tiago", 7), s4("antonio", 8);
        s3 = s4;
        assert(s3.getName() == "antonio");
        s3 = s3;
        assert(s3.getName() == "antonio" && s4.getName() == "antonio");
        Contagem d = diferenca(antes);
        assert(d.handlesCriados == 2 && d.handlesApagados == 0);
        assert(d.corposCriados == 2 && d.corposApagados == 1);
    }
    Contagem d = diferenca(antes);                   // depois das chaves
    assert(d.handlesCriados == 2 && d.handlesApagados == 2);
    assert(d.corposCriados == 2 && d.corposApagados == 2);
}

// ================= Parte 2: classes do Bom-Preco =================

// Copia, atribuicao, auto-atribuicao e destrutor de qualquer handle H.
// a e b devem ter corpos diferentes, cada um com uma so referencia.
template <class H>
static void verificarHandle(const H& a, const H& b) {
    assert(a.refCount() == 1 && b.refCount() == 1);
    Contagem antes = agora();
    {
        H copia(a);                                  // copia: +1 handle, +0 corpo
        assert(a.refCount() == 2 && copia.refCount() == 2);
        assert(diferenca(antes).corposCriados == 0);

        H outro(b);
        assert(b.refCount() == 2);
        outro = copia;                               // outro troca o corpo de b pelo de a
        assert(a.refCount() == 3 && b.refCount() == 1);
        assert(diferenca(antes).corposApagados == 0); // b ainda segura o seu corpo

        H& mesmo = outro;
        outro = mesmo;                               // auto-atribuicao
        assert(a.refCount() == 3);
    }
    assert(a.refCount() == 1 && b.refCount() == 1);  // copias destruidas
    Contagem d = diferenca(antes);
    assert(d.handlesCriados == 2 && d.handlesApagados == 2);
    assert(d.corposCriados == 0 && d.corposApagados == 0);

    // destrutor: um handle novo e sozinho apaga o seu corpo
    antes = agora();
    H* p = new H(a);
    H* q = new H(b);
    *q = *p;
    delete p;
    delete q;
    assert(balanceado(antes) && diferenca(antes).corposApagados == 0);
}

void unit_HandleBody_classesConcretas(void) {
    verificarHandle(Data(2026, 10, 26), Data(2026, 10, 30));
    verificarHandle(Dinheiro::reais(8.40), Dinheiro::reais(11.20));
    verificarHandle(ItemEstoque("BP-1265", "Tomate", 80, 0, 20, true, Data(2026, 10, 30)),
                    ItemEstoque());
    verificarHandle(UsuarioImpl(31, "Pedro Alves", Perfil::OperadorCaixa, 1),
                    UsuarioImpl(21, "Joana Reis", Perfil::RepositorEstoque, 1));
    verificarHandle(SessaoImpl(UsuarioImpl(31, "Pedro Alves", Perfil::OperadorCaixa, 1)),
                    SessaoImpl());
    verificarHandle(ProdutoImpl("BP-1265", "Tomate", "Hortifruti", Dinheiro::reais(8.40), 20),
                    ProdutoImpl("BP-0999", "Feijao", "Mercearia", Dinheiro::reais(6.80), 30));
    verificarHandle(LoteEstoqueImpl(1, 1, "BP-1265", 30, Data(2026, 10, 26), Data(2026, 10, 30)),
                    LoteEstoqueImpl(2, 1, "BP-1265", 50, Data(2026, 10, 26), Data(2026, 11, 5)));
    verificarHandle(VendaImpl(1, 1, "BP-1265", 2, Dinheiro::reais(22.40), Data(2026, 10, 28), 31),
                    VendaImpl());
    verificarHandle(BancoImpl(), BancoImpl());

    BancoImpl banco;
    SessaoImpl gestor(UsuarioImpl(10, "Rafael Lima", Perfil::GestorRede, 0));
    verificarHandle(ServicoCadastrosImpl(gestor, banco), ServicoCadastrosImpl());
    verificarHandle(ServicoEstoqueImpl(gestor, banco), ServicoEstoqueImpl());
    verificarHandle(FabricaImpl(), FabricaImpl());
}

void unit_HandleBody_compartilhamento(void) {
    // handle usado pela interface: a delegacao chega no mesmo corpo
    ProdutoImpl tomate("BP-1265", "Tomate", "Hortifruti", Dinheiro::reais(8.40), 20);
    ProdutoImpl copia(tomate);
    Produto& pelaInterface = copia;
    pelaInterface.setPreco(Dinheiro::reais(11.20));
    assert(tomate.preco() == Dinheiro::reais(11.20));

    LoteEstoqueImpl l1(1, 1, "BP-1265", 30, Data(2026, 10, 26), Data(2026, 10, 30));
    LoteEstoqueImpl l;
    l = l1;
    l.baixar(2);
    assert(l1.saldo() == 28);

    // dois servicos que compartilham o corpo gravam no mesmo banco
    BancoImpl banco;
    BancoImpl mesmoBanco(banco);
    SessaoImpl gestor(UsuarioImpl(10, "Rafael Lima", Perfil::GestorRede, 0));
    ServicoCadastrosImpl cad(gestor, mesmoBanco);
    ServicoCadastrosImpl cad2;
    cad2 = cad;
    DadosProduto d = {"BP-1265", "Tomate", "Hortifruti", Dinheiro::reais(8.40), 20};
    assert(cad2.cadastrarProduto(d).ok());
    assert(banco.quantidadeProdutos() == 1);

    // o banco guarda um produto com corpo proprio: o catalogo nao muda
    // quando o objeto que foi passado para adicionarProduto e alterado
    ProdutoImpl arroz("BP-0501", "Arroz", "Mercearia", Dinheiro::reais(22.00), 40);
    banco.adicionarProduto(arroz);
    arroz.setPreco(Dinheiro::reais(26.90));
    assert(!banco.buscarProduto("BP-0501")->temPreco());
}

void unit_HandleBody_semVazamento(void) {
    // cenario da Sprint 2 inteiro: ao final, todo corpo criado foi destruido.
    // O Relogio guarda uma Data estatica; guardamos a data dele antes e
    // restauramos no final, para o corpo das datas fixadas aqui ser liberado.
    Data dataDoRelogio = Relogio::hoje();
    Contagem antes = agora();
    {
        BancoImpl banco;
        SessaoImpl gestor(UsuarioImpl(10, "Rafael Lima", Perfil::GestorRede, 0));
        ServicoCadastrosImpl cad(gestor, banco);
        DadosProduto tomate = {"BP-1265", "Tomate italiano (kg)", "Hortifruti",
                               Dinheiro::reais(8.40), 20};
        cad.cadastrarProduto(tomate);
        cad.definirPrecoPadrao("BP-1265", Dinheiro::reais(11.20));

        Relogio::fixar(Data(2026, 10, 26));
        SessaoImpl repo(UsuarioImpl(21, "Joana Reis", Perfil::RepositorEstoque, 1));
        ServicoEstoqueImpl estoque(repo, banco);
        estoque.registrarEntrada("BP-1265", 30, Data(2026, 10, 30));
        estoque.registrarEntrada("BP-1265", 50, Data(2026, 11, 5));

        Relogio::fixar(Data(2026, 10, 31));
        SessaoImpl op(UsuarioImpl(31, "Pedro Alves", Perfil::OperadorCaixa, 1));
        ServicoEstoqueImpl caixa(op, banco);
        assert(caixa.registrarVenda("BP-1265", 2).ok());
        assert(banco.buscarLote(2)->saldo() == 48);

        FiltroEstoque f;
        Resultado<std::vector<ItemEstoque> > c = estoque.consultarEstoque(f);
        assert(c.ok() && c.valor.size() == 1 && c.valor[0].quantidade() == 48);

        BancoImpl copiaDoBanco(banco);               // copia do banco inteiro
        assert(copiaDoBanco.quantidadeLotes() == 2);
        assert(diferenca(antes).corposApagados < diferenca(antes).corposCriados);
    }
    Relogio::fixar(dataDoRelogio);
    assert(balanceado(antes));
}

void unit_HandleBody_fabrica(void) {
    Contagem antes = agora();
    {
        // usada pela interface Fabrica, como na main
        Fabrica* fabrica = new FabricaImpl();
        Banco* banco = fabrica->criarBanco();
        Usuario* u = fabrica->criarUsuario(10, "Rafael Lima", Perfil::GestorRede, 0);
        Sessao* s = fabrica->criarSessao(*u);
        ServicoCadastros* cad = fabrica->criarServicoCadastros(*s, *banco);
        ServicoEstoque* est = fabrica->criarServicoEstoque(*s, *banco);
        DadosProduto d = {"BP-1265", "Tomate", "Hortifruti", Dinheiro::reais(8.40), 20};
        assert(cad->cadastrarProduto(d).ok());
        assert(banco->quantidadeProdutos() == 1);

        // delete pela interface chama o destrutor do handle (virtual)
        delete est;
        delete cad;
        delete s;
        delete u;
        delete banco;
        delete fabrica;
    }
    assert(balanceado(antes));
}

void run_unit_tests_HandleBody(void) {
    unit_HandleBody_System_construtor();
    unit_HandleBody_System_copyConstrutor();
    unit_HandleBody_System_operatorAtribuicao();
    unit_HandleBody_System_autoAtribuicao();
    unit_HandleBody_System_destrutor();
    unit_HandleBody_System_main();
    unit_HandleBody_classesConcretas();
    unit_HandleBody_compartilhamento();
    unit_HandleBody_semVazamento();
    unit_HandleBody_fabrica();
}
