/**
 * @file teste_gui.cpp
 * @brief Testes de aceitacao da interface grafica com QTest
 * @details Cada teste monta a aplicacao como o main (fabrica SQLite da
 *          aplicacao.dll com banco ":memory:", carga inicial e a janela criada
 *          pela apresentacao.dll; so interfaces sao incluidas),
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
#include <QMainWindow>
#include <QPushButton>
#include <QSpinBox>
#include <QStatusBar>
#include <QTabBar>
#include <QTabWidget>
#include <QTreeWidget>
#include <QtTest>
#include "aplicacao.h"
#include "interface_grafica.h"

/**
 * @brief Testes de aceitacao das telas
 */
class TesteGui : public QObject {
    Q_OBJECT

private:
    std::unique_ptr<Fabrica>           fabrica_; ///< fabrica SQLite (banco ":memory:")
    std::unique_ptr<Banco>             banco_;   ///< banco do teste
    std::unique_ptr<QMainWindow>       janela_;  ///< janela criada pela apresentacao.dll

    /**
     * @brief Abas da janela principal
     * @return o QTabWidget "abas"
     */
    QTabWidget* abas() { return janela_->findChild<QTabWidget*>("abas"); }

    /**
     * @brief Escolhe o usuario digitando o nome na caixa "Operando como"
     * @param nome nome do usuario (inicio do texto do item)
     */
    void operarComo(const QString& nome) {
        QComboBox* cmb = janela_->findChild<QComboBox*>("cmbUsuario");
        QVERIFY(cmb);
        cmb->setFocus();
        // a busca por teclado do combo junta letras digitadas em sequencia;
        // espera o intervalo para comecar uma busca nova
        QTest::qWait(QApplication::keyboardInputInterval() + 50);
        QTest::keyClicks(cmb, nome);
        QVERIFY2(cmb->currentText().startsWith(nome), qPrintable("nao selecionou " + nome));
        // a barra de status confirma a sessao aberta para esse usuario
        QVERIFY2(janela_->statusBar()->currentMessage().startsWith("Operando como " + nome),
                 qPrintable(janela_->statusBar()->currentMessage()));
    }

    /**
     * @brief Titulos das abas visiveis, na ordem
     * @return lista de titulos
     */
    QStringList abasVisiveis() {
        QStringList t;
        for (int i = 0; i < abas()->count(); ++i)
            if (abas()->isTabVisible(i)) t << abas()->tabText(i);
        return t;
    }

    /**
     * @brief Clica na aba com esse titulo
     * @param titulo titulo da aba
     * @return a tela da aba (nullptr se a aba nao existir ou estiver escondida)
     */
    QWidget* abrirAba(const QString& titulo) {
        QTabBar* barra = abas()->tabBar();
        for (int i = 0; i < abas()->count(); ++i) {
            if (abas()->tabText(i) != titulo || !abas()->isTabVisible(i)) continue;
            QTest::mouseClick(barra, Qt::LeftButton, Qt::NoModifier, barra->tabRect(i).center());
            return abas()->currentIndex() == i ? abas()->currentWidget() : nullptr;
        }
        return nullptr;
    }

    /**
     * @brief Digita o texto tecla a tecla
     * @details Acentos vao como evento com texto, porque QTest::keyClicks so
     *          aceita ASCII.
     * @param campo widget que recebe as teclas
     * @param texto texto a digitar
     */
    static void teclar(QWidget* campo, const QString& texto) {
        for (QChar c : texto) {
            if (c.unicode() < 128) QTest::keyClick(campo, c.toLatin1());
            else QTest::sendKeyEvent(QTest::Click, campo, Qt::Key_unknown, QString(c), Qt::NoModifier);
        }
    }

    /**
     * @brief Apaga o conteudo do campo e digita o texto
     * @param campo widget que recebe as teclas
     * @param texto texto a digitar
     */
    static void digitar(QWidget* campo, const QString& texto) {
        campo->setFocus();
        QTest::keyClick(campo, Qt::Key_A, Qt::ControlModifier);
        QTest::keyClick(campo, Qt::Key_Delete);
        teclar(campo, texto);
    }

    /**
     * @brief Digita uma data ddMMyyyy a partir do dia (o campo avanca de secao sozinho)
     * @param campo   campo de data
     * @param digitos data so com digitos, ex.: "05112026"
     */
    static void digitarData(QDateEdit* campo, const QString& digitos) {
        campo->setFocus();
        campo->setSelectedSection(QDateTimeEdit::DaySection);
        teclar(campo, digitos);
    }

    /**
     * @brief Clica no botao com esse nome de objeto
     * @param tela  tela onde o botao esta
     * @param botao objectName do botao
     */
    static void clicar(QWidget* tela, const char* botao) {
        QPushButton* b = tela->findChild<QPushButton*>(botao);
        QVERIFY2(b, botao);
        QTest::mouseClick(b, Qt::LeftButton);
    }

    /**
     * @brief Procura um widget da tela pelo nome de objeto
     * @tparam T tipo do widget
     * @param tela tela onde procurar
     * @param nome objectName do widget
     * @return o widget (nullptr, com aviso, se nao existir)
     */
    template <class T> static T* campo(QWidget* tela, const char* nome) {
        T* w = tela->findChild<T*>(nome);
        if (!w) qWarning("widget %s nao encontrado", nome);
        return w;
    }

    /**
     * @brief Texto da mensagem de retorno da tela
     * @param tela tela consultada
     * @return texto de lblMensagem
     */
    static QString mensagem(QWidget* tela) { return campo<QLabel>(tela, "lblMensagem")->text(); }
    /**
     * @brief Diz se a mensagem da tela esta em vermelho (erro)
     * @param tela tela consultada
     * @return true se a mensagem e de erro
     */
    static bool mensagemDeErro(QWidget* tela) {
        return campo<QLabel>(tela, "lblMensagem")->styleSheet().contains("#b3261e");
    }

    /**
     * @brief Procura um item da arvore pelo texto da primeira coluna
     * @param arvore arvore da consulta
     * @param texto  texto exato da primeira coluna
     * @return o item (nullptr se nao achar)
     */
    static QTreeWidgetItem* itemDaArvore(QTreeWidget* arvore, const QString& texto) {
        QList<QTreeWidgetItem*> achados =
            arvore->findItems(texto, Qt::MatchExactly | Qt::MatchRecursive, 0);
        return achados.isEmpty() ? nullptr : achados.first();
    }

private slots:
    void initTestCase(); ///< numeros no formato do Brasil
    void init();         ///< monta a aplicacao e mostra a janela antes de cada teste
    void cleanup();      ///< fecha a janela e o banco depois de cada teste

    void abasConformePerfil_data();          ///< usuarios e abas esperadas
    void abasConformePerfil();               ///< cada perfil ve so as suas abas
    void vendaPeloCaixa();                   ///< venda de 35 tomates pelo lote que vence antes
    void vendaRecusadaMostraErro();          ///< venda acima do estoque mostra erro
    void enterNoCodigoRegistraVenda();       ///< Enter no campo de codigo vende
    void trocarUsuarioLimpaVendas();         ///< trocar de usuario limpa a lista do caixa
    void entradaDeEstoque();                 ///< repositor registra um lote novo
    void entradaComValidadeVencida();        ///< lote vencido e recusado
    void cadastroEPrecoPeloGestor();         ///< gestor cadastra produto e define preco
    void precoAbaixoDoCustoMostraErro();     ///< preco abaixo do custo e recusado
    void consultaDoGerente();                ///< arvore do estoque da unidade do gerente
    void categoriaEscolhidaNaLista();        ///< categoria escolhida ou digitada no cadastro
    void consultaDoRepositorMostraCodigos(); ///< consulta mostra a coluna Codigo
    void indicadoresDoGerente();             ///< KPIs da unidade do gerente
    void indicadoresPeriodoInvalido();       ///< periodo com fim antes do inicio
    void indicadoresDoGestorEscolheUnidade();///< gestor escolhe a unidade dos KPIs
    void consultaDoGestorEscolheUnidade();   ///< gestor escolhe a unidade da consulta
    void atalhoSairFechaJanela();            ///< Ctrl+Q fecha a janela
};

void TesteGui::initTestCase() {
    // numeros com virgula, como o usuario digita no Brasil, em qualquer maquina
    QLocale::setDefault(QLocale(QLocale::Portuguese, QLocale::Brazil));
}

void TesteGui::init() {
    Relogio::fixar(Data(2026, 10, 26));
    fabrica_.reset(novaFabricaSQLite(":memory:"));
    banco_.reset(fabrica_->criarBanco());
    QVERIFY(popularDadosIniciais(*fabrica_, *banco_));
    janela_.reset(novaJanelaPrincipal(*fabrica_, *banco_));
    janela_->resize(900, 600);
    janela_->show();
    QVERIFY(QTest::qWaitForWindowExposed(janela_.get()));
}

void TesteGui::cleanup() {
    janela_.reset();
    banco_.reset();
    fabrica_.reset();
}

void TesteGui::abasConformePerfil_data() {
    QTest::addColumn<QString>("usuario");
    QTest::addColumn<QStringList>("abas");
    QTest::newRow("administrador") << "Administrador"
                                   << QStringList{"Consulta de estoque", "Cadastro de produtos",
                                                  "Indicadores"};
    QTest::newRow("gestor") << "Rafael Lima"
                            << QStringList{"Consulta de estoque", "Cadastro de produtos",
                                           "Indicadores"};
    QTest::newRow("repositor") << "Joana Reis"
                               << QStringList{"Entrada de estoque", "Consulta de estoque"};
    QTest::newRow("operador") << "Pedro Alves" << QStringList{"Caixa"};
    QTest::newRow("gerente") << "Fernanda Alves"
                             << QStringList{"Caixa", "Entrada de estoque", "Consulta de estoque",
                                            "Indicadores"};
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
    std::unique_ptr<Banco> relido(fabrica_->criarBanco());   // rele o SQLite
    QCOMPARE(relido->quantidadeVendas(), 1);
    QCOMPARE(relido->buscarLote(1)->saldo(), 0);
    QCOMPARE(relido->buscarLote(2)->saldo(), 45);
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
    // categoria nova: digitada na caixa (a lista so tem as que ja existem)
    digitar(campo<QComboBox>(tela, "cmbCategoria")->lineEdit(), "Mercearia/Bebidas");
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
    std::unique_ptr<Banco> relido(fabrica_->criarBanco());   // rele o SQLite
    QCOMPARE(relido->buscarProduto("BP-5555")->preco().centavos(), 1050LL);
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
    QCOMPARE(arvore->topLevelItem(0)->text(2), QString("220"));

    QTreeWidgetItem* graos = itemDaArvore(arvore, "Graos");
    QVERIFY(graos);
    QCOMPARE(graos->parent()->text(0), QString("Mercearia"));
    QCOMPARE(graos->childCount(), 2);
    QTreeWidgetItem* feijao = itemDaArvore(arvore, "Feijao preto 1 kg");
    QVERIFY(feijao);
    QCOMPARE(feijao->text(1), QString("BP-0999"));                  // codigo do produto
    QCOMPARE(feijao->text(5), QString("sim"));                      // abaixo do minimo
    QCOMPARE(feijao->foreground(0).color(), QColor("#b3261e"));
    QTreeWidgetItem* arroz = itemDaArvore(arvore, "Arroz branco 5 kg");
    QVERIFY(arroz && arroz->text(5).isEmpty());
    QVERIFY(graos->text(1).isEmpty());                              // categoria nao tem codigo
}

void TesteGui::categoriaEscolhidaNaLista() {
    operarComo("Rafael Lima");
    QWidget* tela = abrirAba("Cadastro de produtos");
    QVERIFY(tela);
    QComboBox* categoria = campo<QComboBox>(tela, "cmbCategoria");
    QVERIFY(categoria->isEditable());
    // as categorias padrao da rede e as dos produtos ja cadastrados
    QVERIFY(categoria->findText("Hortifruti") >= 0);
    QVERIFY(categoria->findText("Mercearia/Graos") >= 0);
    QVERIFY(categoria->findText("Padaria") >= 0);
    QVERIFY(categoria->currentText().isEmpty());                  // nada escolhido ainda

    digitar(campo<QLineEdit>(tela, "edtCodigo"), "BP-7777");
    digitar(campo<QLineEdit>(tela, "edtNome"), "Pao de forma");
    categoria->setCurrentIndex(categoria->findText("Padaria"));    // escolhe, sem digitar
    digitar(campo<QDoubleSpinBox>(tela, "spnCusto"), "6,00");
    clicar(tela, "btnCadastrar");
    QVERIFY2(!mensagemDeErro(tela), qPrintable(mensagem(tela)));
    QCOMPARE(QString::fromStdString(banco_->buscarProduto("BP-7777")->categoria()),
             QString("Padaria"));

    // uma categoria nova digitada passa a aparecer na lista
    digitar(campo<QLineEdit>(tela, "edtCodigo"), "BP-7778");
    digitar(campo<QLineEdit>(tela, "edtNome"), "Sabao em po");
    digitar(categoria->lineEdit(), "Limpeza/Roupas");
    clicar(tela, "btnCadastrar");
    QVERIFY2(!mensagemDeErro(tela), qPrintable(mensagem(tela)));
    QVERIFY(categoria->findText("Limpeza/Roupas") >= 0);
}

void TesteGui::consultaDoRepositorMostraCodigos() {
    operarComo("Joana Reis");
    QWidget* tela = abrirAba("Consulta de estoque");
    QVERIFY(tela);
    QTreeWidget* arvore = campo<QTreeWidget>(tela, "arvoreCatalogo");
    QCOMPARE(arvore->headerItem()->text(1), QString::fromUtf8("Código"));
    QTreeWidgetItem* tomate = itemDaArvore(arvore, "Tomate italiano (kg)");
    QVERIFY(tomate);
    QCOMPARE(tomate->text(1), QString("BP-1265"));

    // filtra pela categoria escolhida na lista
    QComboBox* categoria = campo<QComboBox>(tela, "cmbCategoria");
    QCOMPARE(categoria->currentText(), QString("(todas)"));
    categoria->setCurrentIndex(categoria->findText("Laticinios"));
    clicar(tela, "btnConsultar");
    QVERIFY(itemDaArvore(arvore, "Leite integral 1 L"));
    QVERIFY(!itemDaArvore(arvore, "Tomate italiano (kg)"));
    QCOMPARE(itemDaArvore(arvore, "Leite integral 1 L")->text(1), QString("BP-0720"));
}

void TesteGui::indicadoresDoGerente() {
    // o operador vende 2 tomates hoje (26/10)
    operarComo("Pedro Alves");
    QWidget* caixa = abrirAba("Caixa");
    QVERIFY(caixa);
    digitar(campo<QLineEdit>(caixa, "edtCodigo"), "BP-1265");
    digitar(campo<QSpinBox>(caixa, "spnQuantidade"), "2");
    clicar(caixa, "btnVender");
    QCOMPARE(banco_->quantidadeVendas(), 1);

    // a gerente abre os indicadores: calculados na hora, dos ultimos 30 dias
    operarComo("Fernanda Alves");
    QWidget* tela = abrirAba("Indicadores");
    QVERIFY(tela);
    QVERIFY(!campo<QSpinBox>(tela, "spnUnidade")->isEnabled());   // so a propria unidade
    QCOMPARE(campo<QDateEdit>(tela, "dtFim")->date(), QDate(2026, 10, 26));
    QCOMPARE(campo<QDateEdit>(tela, "dtInicio")->date(), QDate(2026, 9, 26));
    QVERIFY2(!mensagemDeErro(tela), qPrintable(mensagem(tela)));
    QVERIFY(campo<QLabel>(tela, "lblRuptura")->text().startsWith("25,0%"));   // feijao
    QVERIFY(campo<QLabel>(tela, "lblVencidos")->text().startsWith("0 unidade"));
    QCOMPARE(campo<QLabel>(tela, "lblVendido")->text(), QString::fromUtf8("R$ 22,40"));
    QCOMPARE(campo<QLabel>(tela, "lblCustoVendido")->text(), QString::fromUtf8("R$ 16,80"));
    QCOMPARE(campo<QLabel>(tela, "lblLucro")->text(), QString::fromUtf8("R$ 5,60  (25,0%)"));
    QVERIFY(campo<QLabel>(tela, "lblGiro")->text().contains("estoque m"));
}

void TesteGui::indicadoresPeriodoInvalido() {
    operarComo("Fernanda Alves");
    QWidget* tela = abrirAba("Indicadores");
    QVERIFY(tela);
    digitarData(campo<QDateEdit>(tela, "dtInicio"), "31102026");
    digitarData(campo<QDateEdit>(tela, "dtFim"), "01102026");
    clicar(tela, "btnCalcular");
    QVERIFY(mensagemDeErro(tela));
    QCOMPARE(mensagem(tela), QString("O fim do periodo e antes do inicio"));
    QCOMPARE(campo<QLabel>(tela, "lblRuptura")->text(), QString("-"));
}

void TesteGui::indicadoresDoGestorEscolheUnidade() {
    operarComo("Rafael Lima");
    QWidget* tela = abrirAba("Indicadores");
    QVERIFY(tela);
    QSpinBox* unidade = campo<QSpinBox>(tela, "spnUnidade");
    QVERIFY(unidade->isEnabled());
    digitar(unidade, "2");
    clicar(tela, "btnCalcular");
    // a unidade 2 nao tem nenhum lote: os 4 produtos em ruptura
    QVERIFY(campo<QLabel>(tela, "lblRuptura")->text().startsWith("100,0%"));
    digitar(unidade, "1");
    clicar(tela, "btnCalcular");
    QVERIFY(campo<QLabel>(tela, "lblRuptura")->text().startsWith("25,0%"));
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
    QCOMPARE(arvore->topLevelItem(0)->text(2), QString("0"));       // estoque so na unidade 1

    digitar(unidade, "1");
    clicar(tela, "btnConsultar");
    QCOMPARE(arvore->topLevelItem(0)->text(2), QString("220"));
}

void TesteGui::atalhoSairFechaJanela() {
    QVERIFY(janela_->isVisible());
    QTest::keyClick(janela_.get(), Qt::Key_Q, Qt::ControlModifier);
    QVERIFY(!janela_->isVisible());
}

QTEST_MAIN(TesteGui)
#include "teste_gui.moc"
