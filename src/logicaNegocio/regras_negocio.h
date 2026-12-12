/**
 * @file regras_negocio.h
 * @brief Regras de negocio configuraveis em tempo de compilacao (inversao de controle)
 * @details Os servicos (ServicoCadastrosGenerico e ServicoEstoqueGenerico) sao
 *          templates que recebem uma classe de regras. O servico e o
 *          "framework": implementa o fluxo de cada caso de uso (validar,
 *          gravar, montar o resultado) e, nos pontos de decisao, chama as
 *          funcoes da classe de regras (Regras::podeRegistrarVenda,
 *          Regras::saiAntes, ...). Quem monta a aplicacao escolhe essa classe
 *          (veja src/app/regras_aplicacao.h), entao o controle de "qual regra
 *          vale" fica invertido: o framework chama o codigo da aplicacao,
 *          resolvido pelo compilador, sem custo de chamada virtual.
 *
 *          Para customizar, derive de RegrasPadrao e esconda so as funcoes que
 *          mudam:
 *          @code
 *          struct RegrasSoAdministradorNoCatalogo : RegrasPadrao {
 *              static bool podeGerirCatalogo(Perfil p) { return p == Perfil::Administrador; }
 *          };
 *          typedef ServicoCadastrosGenerico<RegrasSoAdministradorNoCatalogo> MeuServico;
 *          @endcode
 */
#ifndef REGRAS_NEGOCIO_H
#define REGRAS_NEGOCIO_H

#include <string>
#include <vector>
#include "tipos.h"
#include "lote.h"

/**
 * @brief Regras da rede Bom-Preco definidas no Sprint 2
 * @details Todas as funcoes sao estaticas: a classe so serve para agrupar as
 *          regras e ser passada como parametro de template.
 */
struct RegrasPadrao {
    /**
     * @brief Gestor da rede e administrador cadastram produtos e definem preco
     * @param p perfil do usuario
     * @return true se o perfil pode
     */
    static bool podeGerirCatalogo(Perfil p) {
        return p == Perfil::GestorRede || p == Perfil::Administrador;
    }
    /**
     * @brief Repositor e gerente registram a entrada de lotes na propria unidade
     * @param p perfil do usuario
     * @return true se o perfil pode
     */
    static bool podeRegistrarEntrada(Perfil p) {
        return p == Perfil::RepositorEstoque || p == Perfil::GerenteUnidade;
    }
    /**
     * @brief Operador de caixa e gerente registram vendas na propria unidade
     * @param p perfil do usuario
     * @return true se o perfil pode
     */
    static bool podeRegistrarVenda(Perfil p) {
        return p == Perfil::OperadorCaixa || p == Perfil::GerenteUnidade;
    }
    /**
     * @brief Perfis que consultam o estoque, mas so da propria unidade
     * @param p perfil do usuario
     * @return true se o perfil pode
     */
    static bool consultaSoPropriaUnidade(Perfil p) {
        return p == Perfil::RepositorEstoque || p == Perfil::GerenteUnidade;
    }
    /**
     * @brief Perfis que consultam o estoque de qualquer unidade (informando qual)
     * @param p perfil do usuario
     * @return true se o perfil pode
     */
    static bool consultaQualquerUnidade(Perfil p) {
        return p == Perfil::GestorRede || p == Perfil::Administrador;
    }
    /**
     * @brief Categorias padrao da rede, oferecidas no cadastro e na consulta
     * @return lista de categorias (subcategoria com "/")
     */
    static std::vector<std::string> categoriasPadrao() {
        return {"Bebidas", "Carnes", "Hortifruti", "Laticinios", "Limpeza",
                "Mercearia", "Mercearia/Graos", "Padaria"};
    }
    /**
     * @brief Quem ve os indicadores (KPIs): gerencia da unidade e da rede
     * @param p perfil do usuario
     * @return true para Gerente da Unidade, Gestor da Rede e Administrador
     */
    static bool podeVerIndicadores(Perfil p) {
        return p == Perfil::GerenteUnidade || p == Perfil::GestorRede
            || p == Perfil::Administrador;
    }
    /**
     * @brief Ordem de baixa dos lotes numa venda: FEFO (vence primeiro, sai primeiro)
     * @param a um lote do produto
     * @param b outro lote do mesmo produto
     * @return true se o lote a deve ser usado antes do lote b
     */
    static bool saiAntes(const LoteEstoque& a, const LoteEstoque& b) {
        return a.validade() < b.validade();
    }
};

/**
 * @brief Variante das regras com baixa FIFO (entrou primeiro, sai primeiro)
 * @details Exemplo de customizacao: so a ordem de baixa muda, o resto vem de
 *          RegrasPadrao.
 */
struct RegrasSaidaFIFO : RegrasPadrao {
    /**
     * @brief Ordem FIFO: o lote que entrou primeiro sai primeiro
     * @param a um lote do produto
     * @param b outro lote do mesmo produto
     * @return true se a entrou antes de b (empate: menor id primeiro)
     */
    static bool saiAntes(const LoteEstoque& a, const LoteEstoque& b) {
        if (a.dataEntrada() == b.dataEntrada()) return a.id() < b.id();
        return a.dataEntrada() < b.dataEntrada();
    }
};

#endif
