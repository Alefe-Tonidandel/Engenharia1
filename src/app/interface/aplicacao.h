/**
 * @file aplicacao.h
 * @brief Interface publica de aplicacao.dll: as fabricas e a carga inicial
 * @details Este e o unico cabecalho da DLL de aplicacao que o executavel e os
 *          testes funcionais, BDD e de GUI incluem. Ele so fala de interfaces
 *          (Fabrica, Banco): as fabricas concretas (FabricaSQLite,
 *          FabricaMemoria), as regras escolhidas (RegrasAplicacao) e as classes
 *          das camadas de logica e de dados ficam escondidas dentro da DLL.
 *          Quem recebe o executavel e as DLLs consegue rodar o sistema sem
 *          ter o codigo nem os cabecalhos concretos.
 */
#ifndef APLICACAO_H
#define APLICACAO_H

#include <string>
#include "aplicacao_global.h"
#include "fabrica.h"

/**
 * @brief Cria a familia SQLite da Abstract Factory
 * @details Abre (ou cria) o arquivo do banco. O banco fica aberto enquanto
 *          existir alguma fabrica SQLite e e fechado quando a ultima e
 *          destruida.
 * @param arquivo caminho do arquivo .db (":memory:" para um banco temporario)
 * @return fabrica nova; quem chama e o dono (delete)
 * @throw ErroPersistencia se o banco nao puder ser aberto
 */
APLICACAO_API Fabrica* novaFabricaSQLite(const std::string& arquivo);

/**
 * @brief Cria a familia em memoria da Abstract Factory (nada e gravado)
 * @return fabrica nova; quem chama e o dono (delete)
 */
APLICACAO_API Fabrica* novaFabricaMemoria();

/**
 * @brief Preenche um banco sem usuarios com os dados do Sprint 2
 * @details Cadastra os usuarios da rede, os produtos e precos da Tabela 3 e
 *          lotes como os da Tabela 4, com validades contadas a partir de hoje.
 *          Produtos e lotes passam pelos servicos, entao as regras de negocio
 *          sao respeitadas. Nao faz nada se o banco ja tiver usuarios.
 * @param fabrica fabrica usada para criar sessoes e servicos
 * @param banco   banco a preencher
 * @return true se a carga foi feita
 */
APLICACAO_API bool popularDadosIniciais(Fabrica& fabrica, Banco& banco);

#endif
