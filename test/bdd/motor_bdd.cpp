/**
 * @file motor_bdd.cpp
 * @brief Implementacao do leitor de Gherkin e do registro de passos
 */
#include "motor_bdd.h"
#include <QDir>
#include <QFile>
#include <QTextStream>

namespace {
const QStringList PALAVRAS_PASSO = {"Dado", "Dada", "Dados", "Dadas", "Quando",
                                    "Então", "Entao", "E", "Mas"};

/// Se a linha comeca com "Rotulo:", devolve o resto; senao, string nula
QString depoisDe(const QString& linha, const QStringList& rotulos) {
    for (const QString& r : rotulos)
        if (linha.startsWith(r + ":")) return linha.mid(r.size() + 1).trimmed();
    return QString();
}
}

QVector<CenarioGherkin> lerFeatures(const QString& pasta) {
    QVector<CenarioGherkin> cenarios;
    QDir dir(pasta);
    const QStringList arquivos = dir.entryList(QStringList() << "*.feature", QDir::Files, QDir::Name);
    for (const QString& nome : arquivos) {
        QFile f(dir.filePath(nome));
        if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) continue;
        QTextStream in(&f);
        in.setEncoding(QStringConverter::Utf8);

        QString funcionalidade;
        QVector<PassoGherkin> contexto;
        enum { Descricao, Contexto, Cenario } modo = Descricao;
        int numero = 0;
        while (!in.atEnd()) {
            const QString linha = in.readLine().trimmed();
            ++numero;
            if (linha.isEmpty() || linha.startsWith('#')) continue;

            QString t = depoisDe(linha, {"Funcionalidade"});
            if (!t.isNull()) { funcionalidade = t; modo = Descricao; continue; }
            if (!depoisDe(linha, {"Contexto"}).isNull()) { modo = Contexto; continue; }
            t = depoisDe(linha, {"Cenário", "Cenario", "Exemplo"});
            if (!t.isNull()) {
                CenarioGherkin c;
                c.funcionalidade = funcionalidade;
                c.titulo = t;
                c.passos = contexto;
                cenarios.push_back(c);
                modo = Cenario;
                continue;
            }

            const QString palavra = linha.section(' ', 0, 0);
            if (modo == Descricao || !PALAVRAS_PASSO.contains(palavra)) continue;
            PassoGherkin p = {palavra, linha.section(' ', 1).trimmed(), nome, numero};
            if (modo == Contexto) contexto.push_back(p);
            else cenarios.last().passos.push_back(p);
        }
    }
    return cenarios;
}

void RegistroPassos::definir(const QString& padrao, Acao acao) {
    QRegularExpression re("^" + padrao + "$");
    Q_ASSERT_X(re.isValid(), "RegistroPassos::definir", qPrintable(re.errorString()));
    definicoes_.push_back(qMakePair(re, acao));
}

bool RegistroPassos::executar(const PassoGherkin& passo, QString& erro) const {
    const Acao* escolhida = nullptr;
    QStringList grupos;
    int casaram = 0;
    for (const auto& d : definicoes_) {
        QRegularExpressionMatch m = d.first.match(passo.texto);
        if (!m.hasMatch()) continue;
        ++casaram;
        escolhida = &d.second;
        grupos = m.capturedTexts().mid(1);
    }
    const QString onde = QString("%1:%2 \"%3 %4\"").arg(passo.arquivo).arg(passo.linha)
                                                     .arg(passo.palavra, passo.texto);
    if (casaram == 0) { erro = "Passo sem definicao: " + onde; return false; }
    if (casaram > 1)  { erro = "Passo ambiguo (mais de uma definicao): " + onde; return false; }
    (*escolhida)(grupos);
    return true;
}
