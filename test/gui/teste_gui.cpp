/**
 * @file teste_gui.cpp
 * @brief Testes de aceitacao da interface grafica com QTest
 * @details Cada teste monta a aplicacao como o main (FabricaSQLite com banco
 *          ":memory:", carga inicial, ControladorSessao e JanelaPrincipal),
 *          mostra a janela e a usa como uma pessoa: escolhe o usuario pelo
 *          teclado, clica nas abas e nos botoes e digita nos campos. Depois
 *          confere o que aparece na tela e o que foi gravado no banco.
 *          Roda sem monitor com QT_QPA_PLATFORM=offscreen (configurado no CTest).
 */
#include <memory>
#include <QApplication>
#include <QComboBox>
#include <QDateEdit>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QSpinBox>
#include <QTabBar>
#include <QTabWidget>
#include <QTreeWidget>
#include <QtTest>
#include "fabrica_sqlite.h"
#include "dados_iniciais.h"
#include "banco_sqlite.h"
#include "controlador_sessao.h"
#include "janela_principal.h"

/**
 * @brief Testes de aceitacao das telas
 */
class TesteGui : public QObject {
    Q_OBJECT

private:
    std::unique_ptr<Fabrica>           fabrica_;
    std::unique_ptr<Banco>             banco_;
    std::unique_ptr<ControladorSessao> controlador_;
    std::unique_ptr<JanelaPrincipal>   janela_;

    QTabWidget* abas() { return janela_->findChild<QTabWidget*>("abas"); }

    /// Escolhe o usuario digitando o nome na caixa "Operando como"
    void operarComo(const QString& nome) {
        QComboBox* cmb = janela_->findChild<QComboBox*>("cmbUsuario");
        QVERIFY(cmb);
        cmb->setFocus();
        // a busca por teclado do combo junta letras digitadas em sequencia;
        // espera o intervalo para comecar uma busca nova
        QTest::qWait(QApplication::keyboardInputInterval() + 50);
        QTest::keyClicks(cmb, nome);
        QVERIFY2(cmb->currentText().startsWith(nome), qPrintable("nao selecionou " + nome));
        QVERIFY(controlador_->temSessao());
        QCOMPARE(QString::fromStdString(controlador_->usuarioAtual().nome()), nome);
    }

    /// Titulos das abas visiveis, na ordem
    QStringList abasVisiveis() {
        QStringList t;
        for (int i = 0; i < abas()->count(); ++i)
            if (abas()->isTabVisible(i)) t << abas()->tabText(i);
        return t;
    }

    /// Clica na aba com esse titulo e devolve a tela dela (nullptr se nao der)
    QWidget* abrirAba(const QString& titulo) {
        QTabBar* barra = abas()->tabBar();
        for (int i = 0; i < abas()->count(); ++i) {
            if (abas()->tabText(i) != titulo || !abas()->isTabVisible(i)) continue;
            QTest::mouseClick(barra, Qt::LeftButton, Qt::NoModifier, barra->tabRect(i).center());
            return abas()->currentIndex() == i ? abas()->currentWidget() : nullptr;
        }
        return nullptr;
    }

    /// Digita o texto tecla a tecla (acentos vao como evento com texto,
    /// porque QTest::keyClicks so aceita ASCII)
    static void teclar(QWidget* campo, const QString& texto) {
        for (QChar c : texto) {
            if (c.unicode() < 128) QTest::keyClick(campo, c.toLatin1());
            else QTest::sendKeyEvent(QTest::Click, campo, Qt::Key_unknown, QString(c), Qt::NoModifier);
        }
    }

    /// Apaga o conteudo do campo e digita o texto
    static void digitar(QWidget* campo, const QString& texto) {
        campo->setFocus();
        QTest::keyClick(campo, Qt::Key_A, Qt::ControlModifier);
        QTest::keyClick(campo, Qt::Key_Delete);
        teclar(campo, texto);
    }

    /// Digita uma data ddMMyyyy a partir do dia (o campo avanca de secao sozinho)
    static void digitarData(QDateEdit* campo, const QString& digitos) {
        campo->setFocus();
        campo->setSelectedSection(QDateTimeEdit::DaySection);
        teclar(campo, digitos);
    }

    static void clicar(QWidget* tela, const char* botao) {
        QPushButton* b = tela->findChild<QPushButton*>(botao);
        QVERIFY2(b, botao);
        QTest::mouseClick(b, Qt::LeftButton);
    }

    template <class T> static T* campo(QWidget* tela, const char* nome) {
        T* w = tela->findChild<T*>(nome);
        if (!w) qWarning("widget %s nao encontrado", nome);
        return w;
    }

    static QString mensagem(QWidget* tela) { return campo<QLabel>(tela, "lblMensagem")->text(); }
    static bool mensagemDeErro(QWidget* tela) {
        return campo<QLabel>(tela, "lblMensagem")->styleSheet().contains("#b3261e");
    }

    /// Procura um item da arvore pelo texto da primeira coluna
    static QTreeWidgetItem* itemDaArvore(QTreeWidget* arvore, const QString& texto) {
        QList<QTreeWidgetItem*> achados =
            arvore->findItems(texto, Qt::MatchExactly | Qt::MatchRecursive, 0);
        return achados.isEmpty() ? nullptr : achados.first();
    }

private slots:
    void initTestCase();
    void init();
    void cleanup();

    void abasConformePerfil_data();
    void abasConformePerfil();
    void vendaPeloCaixa();
    void vendaRecusadaMostraErro();
    void enterNoCodigoRegistraVenda();
    void trocarUsuarioLimpaVendas();
    void entradaDeEstoque();
    void entradaComValidadeVencida();
    void cadastroEPrecoPeloGestor();
    void precoAbaixoDoCustoMostraErro();
    void consultaDoGerente();
    void consultaDoGestorEscolheUnidade();
    void atalhoSairFechaJanela();
};

void TesteGui::initTestCase() {
    // numeros com virgula, como o usuario digita no Brasil, em qualquer maquina
    QLocale::setDefault(QLocale(QLocale::Portuguese, QLocale::Brazil));
}

void TesteGui::init() {
    Relogio::fixar(Data(2026, 10, 26));
    fabrica_.reset(new FabricaSQLite(":memory:"));
    banco_.reset(fabrica_->criarBanco());
    QVERIFY(popularDadosIniciais(*fabrica_, *banco_));
    controlador_.reset(new ControladorSessao(*fabrica_, *banco_));
    janela_.reset(new JanelaPrincipal(*controlador_));
    janela_->resize(900, 600);
    janela_->show();
    QVERIFY(QTest::qWaitForWindowExposed(janela_.get()));
}

void TesteGui::cleanup() {
    janela_.reset();
    controlador_.reset();
    banco_.reset();
    fabrica_.reset();
}

void TesteGui::abasConformePerfil_data() {
    QTest::addColumn<QString>("usuario");
    QTest::addColumn<QStringList>("abas");
    QTest::newRow("administrador") << "Administrador"
                                   << QStringList{"Consulta de estoque", "Cadastro de produtos"};
    QTest::newRow("gestor") << "Rafael Lima"
                            << QStringList{"Consulta de estoque", "Cadastro de produtos"};
    QTest::newRow("repositor") << "Joana Reis"
                               << QStringList{"Entrada de estoque", "Consulta de estoque"};
    QTest::newRow("operador") << "Pedro Alves" << QStringList{"Caixa"};
    QTest::newRow("gerente") << "Fernanda Alves"
                             << QStringList{"Caixa", "Entrada de estoque", "Consulta de estoque"};
}

void TesteGui::abasConformePerfil() {
    QFETCH(QString, usuario);
    QFETCH(QStringList, abas);
    operarComo(usuario);
    QCOMPARE(abasVisiveis(), abas);
    QVERIFY(this->abas()->isTabVisible(this->abas()->currentIndex()));   // aba atual permitida
}

void TesteGui::vendaPeloCaixa() {
    operarComo("Pedro Alves");
    QWidget* caixa = abrirAba("Caixa");
    QVERIFY(caixa);
    digitar(campo<QLineEdit>(caixa, "edtCodigo"), "BP-1265");
    digitar(campo<QSpinBox>(caixa, "spnQuantidade"), "35");
    clicar(caixa, "btnVender");

    QListWidget* vendas = campo<QListWidget>(caixa, "lstVendas");
    QCOMPARE(vendas->count(), 1);
    QVERIFY(vendas->item(0)->text().contains("35 x BP-1265"));
    QVERIFY(vendas->item(0)->text().contains(QString::fromUtf8("R$ 392,00")));
    QCOMPARE(campo<QLabel>(caixa, "lblTotal")->text(), QString::fromUtf8("Total da sessão: R$ 392,00"));
    QVERIFY(!mensagemDeErro(caixa));
    QVERIFY(campo<QLineEdit>(caixa, "edtCodigo")->text().isEmpty());   // pronto para a proxima

    // gravado no SQLite: lote que vence antes zerado, o resto do lote seguinte
    BancoSQLite relido;
    QCOMPARE(relido.quantidadeVendas(), 1);
    QCOMPARE(relido.buscarLote(1)->saldo(), 0);
    QCOMPARE(relido.buscarLote(2)->saldo(), 45);
}

void TesteGui::vendaRecusadaMostraErro() {
    operarComo("Pedro Alves");
    QWidget* caixa = abrirAba("Caixa");
    QVERIFY(caixa);
    digitar(campo<QLineEdit>(caixa, "edtCodigo"), "BP-0999");
    clicar(caixa, "btnVender");
    QCOMPARE(mensagem(caixa), QString("Produto sem preco"));
    QVERIFY(mensagemDeErro(caixa));
    QCOMPARE(campo<QListWidget>(caixa, "lstVendas")->count(), 0);
    QCOMPARE(banco_->quantidadeVendas(), 0);
}

void TesteGui::enterNoCodigoRegistraVenda() {
    operarComo("Pedro Alves");
    QWidget* caixa = abrirAba("Caixa");
    QVERIFY(caixa);
    QLineEdit* codigo = campo<QLineEdit>(caixa, "edtCodigo");
    digitar(codigo, "BP-0720");
    QTest::keyClick(codigo, Qt::Key_Return);
    QCOMPARE(campo<QListWidget>(caixa, "lstVendas")->count(), 1);
    QCOMPARE(banco_->quantidadeVendas(), 1);
}

void TesteGui::trocarUsuarioLimpaVendas() {
    operarComo("Pedro Alves");
    QWidget* caixa = abrirAba("Caixa");
    QVERIFY(caixa);
    digitar(campo<QLineEdit>(caixa, "edtCodigo"), "BP-1265");
    clicar(caixa, "btnVender");
    QCOMPARE(campo<QListWidget>(caixa, "lstVendas")->count(), 1);

    operarComo("Fernanda Alves");          // a gerente tambem vende
    QCOMPARE(abrirAba("Caixa"), caixa);
    QCOMPARE(campo<QListWidget>(caixa, "lstVendas")->count(), 0);
    QCOMPARE(campo<QLabel>(caixa, "lblTotal")->text(), QString::fromUtf8("Total da sessão: R$ 0,00"));
}

void TesteGui::entradaDeEstoque() {
    operarComo("Joana Reis");
    QWidget* tela = abrirAba("Entrada de estoque");
    QVERIFY(tela);
    digitar(campo<QLineEdit>(tela, "edtCodigo"), "BP-0999");
    digitar(campo<QSpinBox>(tela, "spnQuantidade"), "60");
    QDateEdit* validade = campo<QDateEdit>(tela, "dtValidade");
    digitarData(validade, "30112026");
    QCOMPARE(validade->date(), QDate(2026, 11, 30));
    clicar(tela, "btnRegistrar");

    QVERIFY2(!mensagemDeErro(tela), qPrintable(mensagem(tela)));
    QListWidget* lista = campo<QListWidget>(tela, "lstRegistros");
    QCOMPARE(lista->count(), 1);
    QVERIFY(lista->item(0)->text().startsWith("Lote 5: 60 x BP-0999"));
    const LoteEstoque* l = banco_->buscarLote(5);
    QVERIFY(l);
    QCOMPARE(l->idUnidade(), 1);
    QVERIFY(l->validade() == Data(2026, 11, 30));
}

void TesteGui::entradaComValidadeVencida() {
    operarComo("Joana Reis");
    QWidget* tela = abrirAba("Entrada de estoque");
    QVERIFY(tela);
    digitar(campo<QLineEdit>(tela, "edtCodigo"), "BP-1265");
    digitar(campo<QSpinBox>(tela, "spnQuantidade"), "10");
    QDateEdit* validade = campo<QDateEdit>(tela, "dtValidade");
    digitarData(validade, "20102026");
    QCOMPARE(validade->date(), QDate(2026, 10, 20));
    clicar(tela, "btnRegistrar");
    QCOMPARE(mensagem(tela), QString("Validade ja passou"));
    QVERIFY(mensagemDeErro(tela));
    QCOMPARE(banco_->quantidadeLotes(), 4);
}

void TesteGui::cadastroEPrecoPeloGestor() {
    operarComo("Rafael Lima");
    QWidget* tela = abrirAba("Cadastro de produtos");
    QVERIFY(tela);
    digitar(campo<QLineEdit>(tela, "edtCodigo"), "BP-5555");
    digitar(campo<QLineEdit>(tela, "edtNome"), QString::fromUtf8("Café torrado 500 g"));
    digitar(campo<QLineEdit>(tela, "edtCategoria"), "Mercearia/Bebidas");
    digitar(campo<QDoubleSpinBox>(tela, "spnCusto"), "8,40");
    digitar(campo<QSpinBox>(tela, "spnEstoqueMinimo"), "15");
    clicar(tela, "btnCadastrar");

    QVERIFY2(!mensagemDeErro(tela), qPrintable(mensagem(tela)));
    const Produto* p = banco_->buscarProduto("BP-5555");
    QVERIFY(p);
    QCOMPARE(QString::fromStdString(p->nome()), QString::fromUtf8("Café torrado 500 g"));
    QCOMPARE(p->custo().centavos(), 840LL);
    QCOMPARE(p->estoqueMinimo(), 15);
    QVERIFY(!p->temPreco());
    QCOMPARE(campo<QLineEdit>(tela, "edtCodigoPreco")->text(), QString("BP-5555"));

    digitar(campo<QDoubleSpinBox>(tela, "spnPreco"), "10,50");
    clicar(tela, "btnDefinirPreco");
    QVERIFY2(!mensagemDeErro(tela), qPrintable(mensagem(tela)));
    QVERIFY(mensagem(tela).contains("R$ 10,50"));
    QCOMPARE(p->preco().centavos(), 1050LL);
    BancoSQLite relido;
    QCOMPARE(relido.buscarProduto("BP-5555")->preco().centavos(), 1050LL);
}

void TesteGui::precoAbaixoDoCustoMostraErro() {
    operarComo("Rafael Lima");
    QWidget* tela = abrirAba("Cadastro de produtos");
    QVERIFY(tela);
    digitar(campo<QLineEdit>(tela, "edtCodigoPreco"), "BP-1265");
    digitar(campo<QDoubleSpinBox>(tela, "spnPreco"), "7,00");
    clicar(tela, "btnDefinirPreco");
    QVERIFY(mensagemDeErro(tela));
    QVERIFY(mensagem(tela).startsWith("Preco deve ser maior que zero"));
    QCOMPARE(banco_->buscarProduto("BP-1265")->preco().centavos(), 1120LL);   // nao mudou
}

void TesteGui::consultaDoGerente() {
    operarComo("Fernanda Alves");
    QWidget* tela = abrirAba("Consulta de estoque");
    QVERIFY(tela);
    QVERIFY(!campo<QSpinBox>(tela, "spnUnidade")->isEnabled());   // so a propria unidade
    QTreeWidget* arvore = campo<QTreeWidget>(tela, "arvoreCatalogo");
    QCOMPARE(arvore->topLevelItemCount(), 1);
    QCOMPARE(arvore->topLevelItem(0)->text(0), QString("Unidade 1"));
    QCOMPARE(arvore->topLevelItem(0)->text(1), QString("220"));

    QTreeWidgetItem* graos = itemDaArvore(arvore, "Graos");
    QVERIFY(graos);
    QCOMPARE(graos->parent()->text(0), QString("Mercearia"));
    QCOMPARE(graos->childCount(), 2);
    QTreeWidgetItem* feijao = itemDaArvore(arvore, "Feijao preto 1 kg");
    QVERIFY(feijao);
    QCOMPARE(feijao->text(4), QString("sim"));                      // abaixo do minimo
    QCOMPARE(feijao->foreground(0).color(), QColor("#b3261e"));
    QTreeWidgetItem* arroz = itemDaArvore(arvore, "Arroz branco 5 kg");
    QVERIFY(arroz && arroz->text(4).isEmpty());
}

void TesteGui::consultaDoGestorEscolheUnidade() {
    operarComo("Rafael Lima");
    QWidget* tela = abrirAba("Consulta de estoque");
    QVERIFY(tela);
    QSpinBox* unidade = campo<QSpinBox>(tela, "spnUnidade");
    QVERIFY(unidade->isEnabled());
    digitar(unidade, "2");
    clicar(tela, "btnConsultar");
    QTreeWidget* arvore = campo<QTreeWidget>(tela, "arvoreCatalogo");
    QCOMPARE(arvore->topLevelItem(0)->text(0), QString("Unidade 2"));
    QCOMPARE(arvore->topLevelItem(0)->text(1), QString("0"));       // estoque so na unidade 1

    digitar(unidade, "1");
    clicar(tela, "btnConsultar");
    QCOMPARE(arvore->topLevelItem(0)->text(1), QString("220"));
}

void TesteGui::atalhoSairFechaJanela() {
    QVERIFY(janela_->isVisible());
    QTest::keyClick(janela_.get(), Qt::Key_Q, Qt::ControlModifier);
    QVERIFY(!janela_->isVisible());
}

QTEST_MAIN(TesteGui)
#include "teste_gui.moc"
