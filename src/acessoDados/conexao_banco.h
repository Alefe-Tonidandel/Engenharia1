/**
 * @file conexao_banco.h
 * @brief ConexaoBanco: conexao unica com o SQLite (padrao Singleton)
 */
#ifndef CONEXAO_BANCO_H
#define CONEXAO_BANCO_H

#include <string>
#include <QSqlDatabase>
#include "dados_global.h"

/**
 * @brief Conexao com o banco SQLite, unica no processo (Singleton)
 * @details O construtor e privado e a copia e proibida: o unico objeto e o
 *          devolvido por instancia(). Ele e criado na primeira chamada e fica
 *          definido em conexao_banco.cpp, dentro de acessoDados.dll, entao todos
 *          os componentes (exe, testes) enxergam a mesma instancia.
 *
 *          abrir() cria as tabelas que ainda nao existirem (esquema abaixo).
 *          Use ":memory:" para um banco temporario, so em memoria.
 *
 *          Esquema relacional:
 *          - produtos(codigo PK, nome, categoria, custo_centavos, preco_centavos, estoque_minimo)
 *          - usuarios(id PK, nome, perfil, id_unidade)
 *          - lotes(id PK, id_unidade, codigo_produto FK produtos, quantidade_inicial, saldo, data_entrada, validade)
 *          - vendas(id PK, id_unidade, codigo_produto FK produtos, quantidade, valor_total_centavos, data, id_usuario)
 *
 *          Datas sao gravadas como texto ISO (aaaa-mm-dd) e dinheiro em centavos.
 */
class DADOS_API ConexaoBanco {
public:
    /// @return a instancia unica (criada na primeira chamada)
    static ConexaoBanco& instancia();

    ConexaoBanco(const ConexaoBanco&) = delete;            ///< Singleton: sem copia
    ConexaoBanco& operator=(const ConexaoBanco&) = delete; ///< Singleton: sem atribuicao

    /**
     * @brief Abre (ou cria) o arquivo do banco e garante as tabelas
     * @param caminho caminho do arquivo .db, ou ":memory:"
     * @throw ErroPersistencia se o driver QSQLITE faltar ou o arquivo nao abrir
     * @details Se ja houver uma conexao aberta, ela e fechada antes.
     */
    void abrir(const std::string& caminho);
    /// Fecha a conexao (nao faz nada se ja estiver fechada)
    void fechar();
    /// @return true se ha uma conexao aberta
    bool aberta() const;
    /// @return caminho passado para abrir()
    const std::string& caminho() const;
    /**
     * @brief Conexao do Qt, usada pelos mappers
     * @return a conexao aberta
     * @throw ErroPersistencia se a conexao estiver fechada
     */
    QSqlDatabase banco() const;

private:
    ConexaoBanco();  ///< privado: so instancia() cria
    ~ConexaoBanco(); ///< fecha a conexao no fim do programa
    void criarEsquema(); ///< CREATE TABLE IF NOT EXISTS de todas as tabelas

    std::string caminho_; ///< arquivo aberto
    bool        aberta_;  ///< estado da conexao
};

#endif
