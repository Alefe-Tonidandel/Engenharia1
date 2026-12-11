/**
 * @file motor_bdd.h
 * @brief Motor BDD minimo: le arquivos .feature (Gherkin pt-BR) e executa os passos
 * @details Faz o papel do Cucumber para os testes de aceitacao: os cenarios
 *          ficam escritos em Gherkin (Funcionalidade, Contexto, Cenario, Dado,
 *          Quando, Entao, E, Mas) e cada passo e ligado a uma definicao por
 *          expressao regular. Os passos do Contexto sao colocados antes dos
 *          passos de cada cenario do mesmo arquivo.
 */
#ifndef MOTOR_BDD_H
#define MOTOR_BDD_H

#include <functional>
#include <QRegularExpression>
#include <QString>
#include <QStringList>
#include <QVector>

/// Um passo do cenario, como esta no arquivo
struct PassoGherkin {
    QString palavra; ///< Dado, Quando, Entao, E ou Mas
    QString texto;   ///< o resto da linha (o que e casado com as definicoes)
    QString arquivo; ///< arquivo .feature
    int     linha;   ///< linha no arquivo
};

/// Um cenario pronto para executar (com os passos do Contexto na frente)
struct CenarioGherkin {
    QString funcionalidade;        ///< titulo da Funcionalidade
    QString titulo;                ///< titulo do Cenario
    QVector<PassoGherkin> passos;  ///< passos em ordem
};

/**
 * @brief Le todos os .feature de uma pasta
 * @param pasta pasta com os arquivos
 * @return os cenarios, na ordem dos arquivos (alfabetica) e das linhas
 */
QVector<CenarioGherkin> lerFeatures(const QString& pasta);

/**
 * @brief Registro das definicoes de passos
 */
class RegistroPassos {
public:
    /// acao executada quando o passo casa; recebe os grupos capturados
    typedef std::function<void(const QStringList&)> Acao;

    /**
     * @brief Define um passo
     * @param padrao expressao regular do texto do passo (sem a palavra-chave)
     * @param acao   o que fazer; pode usar QVERIFY/QCOMPARE
     */
    void definir(const QString& padrao, Acao acao);

    /**
     * @brief Executa o passo com a unica definicao que casar
     * @param passo passo do cenario
     * @param erro  [saida] motivo, se nenhuma (ou mais de uma) definicao casar
     * @return false se o passo nao tem definicao unica
     */
    bool executar(const PassoGherkin& passo, QString& erro) const;

private:
    QVector<QPair<QRegularExpression, Acao> > definicoes_; ///< padrao -> acao
};

#endif
