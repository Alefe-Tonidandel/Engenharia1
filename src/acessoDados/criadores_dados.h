/**
 * @file criadores_dados.h
 * @brief Factory Methods da camada de acesso a dados: criam os bancos devolvendo a interface Banco
 * @details Quem chama (as fabricas) so ve a interface Banco; BancoImpl,
 *          BancoSQLite e o Singleton ConexaoBanco ficam escondidos no .cpp.
 */
#ifndef CRIADORES_DADOS_H
#define CRIADORES_DADOS_H

#include <string>
#include "dados_global.h"
#include "banco.h"

/**
 * @brief Cria um banco vazio, guardado so na memoria
 * @return novo Banco (apagar com delete)
 */
DADOS_API Banco* novoBancoEmMemoria();

/**
 * @brief Cria um banco ligado ao banco de dados SQLite aberto
 * @details Carrega o que ja esta gravado. Exige abrirBancoDeDados() antes.
 * @return novo Banco (apagar com delete)
 */
DADOS_API Banco* novoBancoSQLite();

/**
 * @brief Abre (ou cria) o arquivo SQLite e as tabelas que faltam
 * @param caminho arquivo .db (":memory:" = banco so na memoria)
 * @throw ErroPersistencia se o arquivo nao puder ser aberto
 */
DADOS_API void abrirBancoDeDados(const std::string& caminho);

/// @brief Fecha o banco de dados (nao faz nada se ja estiver fechado)
DADOS_API void fecharBancoDeDados();

/// @return true se ha um banco de dados aberto
DADOS_API bool bancoDeDadosAberto();

#endif
