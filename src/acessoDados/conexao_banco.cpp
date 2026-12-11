/**
 * @file conexao_banco.cpp
 * @brief Implementacao de ConexaoBanco
 */
#include "conexao_banco.h"
#include <QSqlError>
#include <QSqlQuery>
#include <QString>
#include "erro_persistencia.h"

namespace {
/// nome da conexao no registro de conexoes do Qt
const char* const NOME_CONEXAO = "bompreco";

/// comandos de criacao das tabelas, em ordem de dependencia
const char* const ESQUEMA[] = {
    "PRAGMA foreign_keys = ON",
    "CREATE TABLE IF NOT EXISTS produtos ("
    "  codigo         TEXT PRIMARY KEY,"
    "  nome           TEXT NOT NULL,"
    "  categoria      TEXT NOT NULL,"
    "  custo_centavos INTEGER NOT NULL CHECK (custo_centavos >= 0),"
    "  preco_centavos INTEGER NOT NULL DEFAULT 0,"
    "  estoque_minimo INTEGER NOT NULL CHECK (estoque_minimo >= 0))",
    "CREATE TABLE IF NOT EXISTS usuarios ("
    "  id         INTEGER PRIMARY KEY,"
    "  nome       TEXT NOT NULL,"
    "  perfil     INTEGER NOT NULL,"
    "  id_unidade INTEGER NOT NULL,"
    "  login      TEXT NOT NULL UNIQUE,"
    "  hash_senha TEXT NOT NULL)",
    "CREATE TABLE IF NOT EXISTS lotes ("
    "  id                 INTEGER PRIMARY KEY,"
    "  id_unidade         INTEGER NOT NULL,"
    "  codigo_produto     TEXT NOT NULL REFERENCES produtos(codigo),"
    "  quantidade_inicial INTEGER NOT NULL CHECK (quantidade_inicial > 0),"
    "  saldo              INTEGER NOT NULL CHECK (saldo >= 0),"
    "  data_entrada       TEXT NOT NULL,"
    "  validade           TEXT NOT NULL)",
    "CREATE TABLE IF NOT EXISTS vendas ("
    "  id                   INTEGER PRIMARY KEY,"
    "  id_unidade           INTEGER NOT NULL,"
    "  codigo_produto       TEXT NOT NULL REFERENCES produtos(codigo),"
    "  quantidade           INTEGER NOT NULL CHECK (quantidade > 0),"
    "  valor_total_centavos INTEGER NOT NULL,"
    "  data                 TEXT NOT NULL,"
    "  id_usuario           INTEGER NOT NULL)",
    "CREATE INDEX IF NOT EXISTS idx_lotes_produto ON lotes(id_unidade, codigo_produto)"
};
}

ConexaoBanco& ConexaoBanco::instancia() {
    static ConexaoBanco unica;   // criada na primeira chamada (thread-safe em C++11)
    return unica;
}

ConexaoBanco::ConexaoBanco() : caminho_(), aberta_(false) {}

ConexaoBanco::~ConexaoBanco() {
    fechar();
}

void ConexaoBanco::abrir(const std::string& caminho) {
    fechar();
    if (!QSqlDatabase::isDriverAvailable("QSQLITE"))
        throw ErroPersistencia("Driver QSQLITE do Qt nao encontrado");
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", NOME_CONEXAO);
        db.setDatabaseName(QString::fromStdString(caminho));
        if (!db.open()) {
            std::string erro = db.lastError().text().toStdString();
            db = QSqlDatabase();
            QSqlDatabase::removeDatabase(NOME_CONEXAO);
            throw ErroPersistencia("Nao foi possivel abrir o banco: " + erro);
        }
    }
    caminho_ = caminho;
    aberta_ = true;
    criarEsquema();
}

void ConexaoBanco::fechar() {
    if (!aberta_) return;
    {
        QSqlDatabase db = QSqlDatabase::database(NOME_CONEXAO, false);
        db.close();
    }   // a copia local precisa sair de escopo antes do removeDatabase
    QSqlDatabase::removeDatabase(NOME_CONEXAO);
    aberta_ = false;
}

bool ConexaoBanco::aberta() const { return aberta_; }

const std::string& ConexaoBanco::caminho() const { return caminho_; }

QSqlDatabase ConexaoBanco::banco() const {
    if (!aberta_)
        throw ErroPersistencia("Conexao com o banco nao foi aberta");
    return QSqlDatabase::database(NOME_CONEXAO, false);
}

void ConexaoBanco::criarEsquema() {
    QSqlQuery q(banco());
    for (const char* comando : ESQUEMA) {
        if (!q.exec(QString::fromUtf8(comando))) {
            std::string erro = q.lastError().text().toStdString();
            fechar();
            throw ErroPersistencia("Erro ao criar o esquema: " + erro);
        }
    }
}
