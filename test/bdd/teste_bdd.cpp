/**
 * @file teste_bdd.cpp
 * @brief Testes de aceitacao BDD: executa os cenarios Gherkin da pasta features
 * @details Cada cenario vira uma linha de um teste QTest orientado a dados. O
 *          "mundo" de cada cenario e a aplicacao montada como no main (fabrica
 *          SQLite da aplicacao.dll com banco ":memory:"), e os passos Quando
 *          chamam os mesmos servicos que as telas usam. So interfaces sao
 *          incluidas: tudo e criado pela fabrica.
 */
#include <memory>
#include <QDate>
#include <QtTest>
#include "motor_bdd.h"
#include "aplicacao.h"

namespace {

/// Estado de um cenario: a aplicacao montada e o resultado da ultima operacao
struct Mundo {
    std::unique_ptr<Fabrica>          fabrica;
    std::unique_ptr<Banco>            banco;
    std::unique_ptr<Sessao>           sessao;
    std::unique_ptr<ServicoCadastros> cadastros;
    std::unique_ptr<ServicoEstoque>   estoque;
    bool        houveOperacao = false;
    Erro        ultimoErro = Erro::Nenhum;
    std::string ultimaMensagem;
    const Venda* ultimaVenda = nullptr;
    std::shared_ptr<const ComponenteCatalogo> catalogo;
    Indicadores indicadores;

    Mundo() : fabrica(novaFabricaSQLite(":memory:")), banco(fabrica->criarBanco()) {}
    ~Mundo() {   // servicos -> sessao -> banco -> fabrica
        estoque.reset(); cadastros.reset(); sessao.reset(); banco.reset(); fabrica.reset();
    }
    template <class T> void registrar(const Resultado<T>& r) {
        houveOperacao = true;
        ultimoErro = r.erro;
        ultimaMensagem = r.mensagem;
    }
};

/// Soma dos saldos dos lotes validos de um produto numa unidade (pela interface Banco)
int saldoValido(const Banco& banco, int unidade, const std::string& codigo, const Data& hoje) {
    int total = 0;
    for (int i = 0; i < banco.quantidadeLotes(); ++i) {
        const LoteEstoque& l = banco.lote(i);
        if (l.idUnidade() == unidade && l.codigoProduto() == codigo && !l.vencido(hoje))
            total += l.saldo();
    }
    return total;
}

QString nomeErro(Erro e) {
    switch (e) {
    case Erro::Nenhum:              return "Nenhum";
    case Erro::CampoVazio:          return "CampoVazio";
    case Erro::Duplicado:           return "Duplicado";
    case Erro::QuantidadeInvalida:  return "QuantidadeInvalida";
    case Erro::CustoInvalido:       return "CustoInvalido";
    case Erro::PrecoAbaixoDoCusto:  return "PrecoAbaixoDoCusto";
    case Erro::ValidadeVencida:     return "ValidadeVencida";
    case Erro::ProdutoSemPreco:     return "ProdutoSemPreco";
    case Erro::NaoEncontrado:       return "NaoEncontrado";
    case Erro::EstoqueInsuficiente: return "EstoqueInsuficiente";
    case Erro::UnidadeNaoInformada: return "UnidadeNaoInformada";
    case Erro::AcessoNegado:        return "AcessoNegado";
    case Erro::FalhaPersistencia:   return "FalhaPersistencia";
    case Erro::PeriodoInvalido:     return "PeriodoInvalido";
    }
    return "?";
}

/// "8,40" -> Dinheiro
Dinheiro dinheiro(const QString& texto) {
    return Dinheiro::reais(QString(texto).replace(',', '.').toDouble());
}

/// "30/10/2026" -> Data
Data data(const QString& texto) {
    QDate d = QDate::fromString(texto, "dd/MM/yyyy");
    return Data(d.year(), d.month(), d.day());
}

/// 0,25 -> "25,0" (porcentagem com uma casa, virgula decimal)
QString porcentagem(double x) {
    return QString::number(x * 100.0, 'f', 1).replace('.', ',');
}

/// Procura um no da arvore do catalogo pelo nome (busca em profundidade)
const ComponenteCatalogo* acharNo(const ComponenteCatalogo& no, const std::string& nome) {
    if (no.nome() == nome) return &no;
    for (int i = 0; i < no.quantidadeFilhos(); ++i)
        if (const ComponenteCatalogo* achado = acharNo(no.filho(i), nome)) return achado;
    return nullptr;
}

} // namespace

/**
 * @brief Classe QTest que executa os cenarios BDD
 */
class TesteBdd : public QObject {
    Q_OBJECT

private:
    RegistroPassos passos_;            ///< passos Dado/Quando/Entao registrados
    std::unique_ptr<Mundo> mundo_;     ///< estado do cenario em execucao
    QVector<CenarioGherkin> cenarios_; ///< cenarios lidos dos arquivos .feature

    /**
     * @brief Mundo do cenario em execucao
     * @return referencia ao mundo atual
     */
    Mundo& m() { return *mundo_; }
    /// Registra as expressoes regulares de todos os passos e o que cada uma faz
    void definirPassos();

private slots:
    void initTestCase(); ///< le os arquivos .feature e registra os passos
    void cenario_data(); ///< uma linha de dados por cenario
    void cenario();      ///< executa os passos de um cenario num mundo novo
    void cleanup();      ///< descarta o mundo do cenario
};

void TesteBdd::initTestCase() {
    cenarios_ = lerFeatures(QStringLiteral(BDD_FEATURES));
    QVERIFY2(cenarios_.size() >= 20, "os arquivos .feature nao foram encontrados");
    definirPassos();
}

void TesteBdd::cenario_data() {
    QTest::addColumn<int>("indice");
    for (int i = 0; i < cenarios_.size(); ++i)
        QTest::newRow(qPrintable(cenarios_[i].funcionalidade + " / " + cenarios_[i].titulo)) << i;
}

void TesteBdd::cenario() {
    QFETCH(int, indice);
    const CenarioGherkin& c = cenarios_[indice];
    mundo_.reset();                 // fecha a conexao do cenario anterior
    mundo_.reset(new Mundo());
    for (const PassoGherkin& p : c.passos) {
        qInfo().noquote() << "   " << p.palavra << p.texto;
        QString erro;
        if (!passos_.executar(p, erro))
            QFAIL(qPrintable(erro));
        if (QTest::currentTestFailed()) {
            qWarning().noquote() << "falhou no passo" << p.arquivo + ":" + QString::number(p.linha);
            return;
        }
    }
}

void TesteBdd::cleanup() {
    mundo_.reset();
}

void TesteBdd::definirPassos() {
    RegistroPassos& r = passos_;
    const QString DIN = "R\\$ ([\\d.,]+)";
    const QString DATA = "(\\d{2}/\\d{2}/\\d{4})";
    const QString QUEM = "(?:ele|ela)";

    // ------------------------------- Dado -------------------------------
    r.definir("(?:que )?hoje é " + DATA, [](const QStringList& a) {
        Relogio::fixar(data(a[0]));
    });
    r.definir("(?:que )?os usuários da rede estão cadastrados", [this](const QStringList&) {
        DadosUsuario usuarios[] = {
            {1,  "Administrador",  Perfil::Administrador,    0},
            {10, "Rafael Lima",    Perfil::GestorRede,       0},
            {21, "Joana Reis",     Perfil::RepositorEstoque, 1},
            {31, "Pedro Alves",    Perfil::OperadorCaixa,    1},
            {32, "Lucas Melo",     Perfil::OperadorCaixa,    2},
            {41, "Fernanda Alves", Perfil::GerenteUnidade,   1}};
        for (const DadosUsuario& u : usuarios) m().banco->adicionarUsuario(u);
    });
    r.definir("(?:que )?o banco tem os dados iniciais da rede", [this](const QStringList&) {
        QVERIFY(popularDadosIniciais(*m().fabrica, *m().banco));
    });
    r.definir("(?:que )?o produto \"([^\"]+)\" está cadastrado com custo de " + DIN +
              "(?: e preço de " + DIN + ")?", [this](const QStringList& a) {
        DadosProduto d = {a[0].toStdString(), "Produto " + a[0].toStdString(), "Geral",
                          dinheiro(a[1]), 0};
        m().banco->adicionarProduto(d);
        if (a.size() > 2 && !a[2].isEmpty()) {
            Produto* p = m().banco->buscarProduto(d.codigo);
            p->setPreco(dinheiro(a[2]));
            m().banco->atualizarProduto(*p);
        }
    });
    r.definir("(?:que )?existe um lote de (\\d+) unidades? de \"([^\"]+)\" na unidade (\\d+) "
              "com validade " + DATA, [this](const QStringList& a) {
        m().banco->adicionarLote(a[2].toInt(), a[1].toStdString(), a[0].toInt(),
                                 Relogio::hoje(), data(a[3]));
    });
    r.definir("(?:que )?\"([^\"]+)\" está operando o sistema", [this](const QStringList& a) {
        const Usuario* u = nullptr;
        for (int i = 0; i < m().banco->quantidadeUsuarios(); ++i)
            if (m().banco->usuario(i).nome() == a[0].toStdString()) u = &m().banco->usuario(i);
        QVERIFY2(u, qPrintable("usuario nao cadastrado: " + a[0]));
        m().estoque.reset();
        m().cadastros.reset();
        m().sessao.reset(m().fabrica->criarSessao(*u));
        m().cadastros.reset(m().fabrica->criarServicoCadastros(*m().sessao, *m().banco));
        m().estoque.reset(m().fabrica->criarServicoEstoque(*m().sessao, *m().banco));
    });

    // ------------------------------- Quando -------------------------------
    r.definir(QUEM + " cadastra o produto \"([^\"]+)\" \"([^\"]+)\" da categoria \"([^\"]+)\" "
              "com custo de " + DIN + " e estoque mínimo (\\d+)", [this](const QStringList& a) {
        DadosProduto d = {a[0].toStdString(), a[1].toStdString(), a[2].toStdString(),
                          dinheiro(a[3]), a[4].toInt()};
        m().registrar(m().cadastros->cadastrarProduto(d));
    });
    r.definir(QUEM + " define o preço de \"([^\"]+)\" como " + DIN, [this](const QStringList& a) {
        m().registrar(m().cadastros->definirPrecoPadrao(a[0].toStdString(), dinheiro(a[1])));
    });
    r.definir(QUEM + " registra a entrada de (\\d+) unidades? de \"([^\"]+)\" com validade " + DATA,
              [this](const QStringList& a) {
        m().registrar(m().estoque->registrarEntrada(a[1].toStdString(), a[0].toInt(), data(a[2])));
    });
    r.definir(QUEM + " vende (\\d+) unidades? de \"([^\"]+)\"", [this](const QStringList& a) {
        Resultado<const Venda*> v = m().estoque->registrarVenda(a[1].toStdString(), a[0].toInt());
        m().registrar(v);
        m().ultimaVenda = v.ok() ? v.valor : nullptr;
    });
    r.definir(QUEM + " consulta o estoque(?: da unidade (\\d+))?", [this](const QStringList& a) {
        FiltroEstoque f;
        if (!a.isEmpty() && !a[0].isEmpty()) f.idUnidade = a[0].toInt();
        Resultado<std::shared_ptr<const ComponenteCatalogo> > c = m().estoque->consultarCatalogo(f);
        m().registrar(c);
        m().catalogo = c.valor;
    });

    r.definir(QUEM + " consulta os indicadores(?: da unidade (\\d+))? de " + DATA + " a " + DATA,
              [this](const QStringList& a) {
        FiltroIndicadores f;
        if (!a[0].isEmpty()) f.idUnidade = a[0].toInt();
        f.inicio = data(a[1]);
        f.fim = data(a[2]);
        Resultado<Indicadores> k = m().estoque->consultarIndicadores(f);
        m().registrar(k);
        m().indicadores = k.valor;
    });

    // ------------------------------- Entao -------------------------------
    r.definir("a operação é concluída", [this](const QStringList&) {
        QVERIFY2(m().houveOperacao, "nenhuma operacao foi feita");
        QVERIFY2(m().ultimoErro == Erro::Nenhum,
                 qPrintable("a operacao falhou: " + QString::fromStdString(m().ultimaMensagem)));
    });
    r.definir("a operação é recusada com o erro \"(\\w+)\"", [this](const QStringList& a) {
        QVERIFY2(m().houveOperacao, "nenhuma operacao foi feita");
        QCOMPARE(nomeErro(m().ultimoErro), a[0]);
    });
    r.definir("o produto \"([^\"]+)\" está no catálogo sem preço", [this](const QStringList& a) {
        const Produto* p = m().banco->buscarProduto(a[0].toStdString());
        QVERIFY2(p, "produto fora do catalogo");
        QVERIFY(!p->temPreco());
    });
    r.definir("o preço de \"([^\"]+)\" é " + DIN, [this](const QStringList& a) {
        const Produto* p = m().banco->buscarProduto(a[0].toStdString());
        QVERIFY(p && p->temPreco());
        QCOMPARE(p->preco().centavos(), dinheiro(a[1]).centavos());
    });
    r.definir("o lote (\\d+) fica com saldo (\\d+)", [this](const QStringList& a) {
        const LoteEstoque* l = m().banco->buscarLote(a[0].toInt());
        QVERIFY2(l, "lote inexistente");
        QCOMPARE(l->saldo(), a[1].toInt());
    });
    r.definir("a venda tem valor total de " + DIN, [this](const QStringList& a) {
        QVERIFY2(m().ultimaVenda, "nenhuma venda registrada");
        QCOMPARE(m().ultimaVenda->valorTotal().centavos(), dinheiro(a[0]).centavos());
    });
    r.definir("o total de vendas registradas é (\\d+)", [this](const QStringList& a) {
        QCOMPARE(m().banco->quantidadeVendas(), a[0].toInt());
    });
    r.definir("a unidade (\\d+) tem (\\d+) unidades? válidas? de \"([^\"]+)\"",
              [this](const QStringList& a) {
        QCOMPARE(saldoValido(*m().banco, a[0].toInt(), a[2].toStdString(),
                             Relogio::hoje()), a[1].toInt());
    });
    r.definir("a categoria \"([^\"]+)\" mostra (\\d+) unidades? (válidas?|vencidas?)",
              [this](const QStringList& a) {
        QVERIFY2(m().catalogo, "nenhuma consulta feita");
        const ComponenteCatalogo* no = acharNo(*m().catalogo, a[0].toStdString());
        QVERIFY2(no && no->ehCategoria(), qPrintable("categoria nao encontrada: " + a[0]));
        int valor = a[2].startsWith("válid") ? no->quantidadeValida() : no->quantidadeVencida();
        QCOMPARE(valor, a[1].toInt());
    });
    r.definir("a taxa de ruptura é ([\\d,]+)%", [this](const QStringList& a) {
        QCOMPARE(porcentagem(m().indicadores.taxaRuptura()), a[0]);
    });
    r.definir("há (\\d+) unidades? vencidas?, com custo de " + DIN, [this](const QStringList& a) {
        QCOMPARE(m().indicadores.quantidadeVencida(), a[0].toInt());
        QCOMPARE(m().indicadores.valorVencido().centavos(), dinheiro(a[1]).centavos());
    });
    r.definir("o valor vendido é " + DIN, [this](const QStringList& a) {
        QCOMPARE(m().indicadores.valorVendido().centavos(), dinheiro(a[0]).centavos());
    });
    r.definir("o lucro é " + DIN + " com margem de ([\\d,]+)%", [this](const QStringList& a) {
        QCOMPARE(m().indicadores.lucro().centavos(), dinheiro(a[0]).centavos());
        QCOMPARE(porcentagem(m().indicadores.margem()), a[1]);
    });
    r.definir("o giro de estoque é ([\\d,]+)", [this](const QStringList& a) {
        QCOMPARE(QString::number(m().indicadores.giro(), 'f', 2).replace('.', ','), a[0]);
    });
    r.definir("\"([^\"]+)\" aparece abaixo do mínimo", [this](const QStringList& a) {
        QVERIFY2(m().catalogo, "nenhuma consulta feita");
        const ComponenteCatalogo* no = acharNo(*m().catalogo, a[0].toStdString());
        QVERIFY2(no && !no->ehCategoria(), qPrintable("produto nao encontrado: " + a[0]));
        QCOMPARE(no->produtosAbaixoDoMinimo(), 1);
    });
}

QTEST_GUILESS_MAIN(TesteBdd)
#include "teste_bdd.moc"
