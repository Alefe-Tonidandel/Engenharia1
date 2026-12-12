/**
 * @file filtro_estoque.h
 * @brief Struct FiltroEstoque, parametro da consulta de estoque
 */
#ifndef FILTRO_ESTOQUE_H
#define FILTRO_ESTOQUE_H

#include <optional>
#include <string>

/**
 * @brief Filtro da consulta de estoque
 * @details Qual unidade e qual categoria deve ser feita a consulta.
 *          Fica num header proprio para a interface ServicoEstoque nao
 *          depender da classe concreta ItemEstoque so por causa do filtro.
 */
struct FiltroEstoque {
    std::optional<int> idUnidade; ///< unidade (obrigatoria para gestor/admin)
    std::string categoria;        ///< categoria; vazia = todas
};

#endif
