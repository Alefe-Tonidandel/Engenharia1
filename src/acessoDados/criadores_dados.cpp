/**
 * @file criadores_dados.cpp
 * @brief Implementacao dos Factory Methods da camada de acesso a dados
 */
#include "criadores_dados.h"
#include "banco_impl.h"
#include "banco_sqlite.h"
#include "conexao_banco.h"

Banco* novoBancoEmMemoria() {
    return new BancoImpl();
}

Banco* novoBancoSQLite() {
    return new BancoSQLite();
}

void abrirBancoDeDados(const std::string& caminho) {
    ConexaoBanco::instancia().abrir(caminho);
}

void fecharBancoDeDados() {
    ConexaoBanco::instancia().fechar();
}

bool bancoDeDadosAberto() {
    return ConexaoBanco::instancia().aberta();
}
