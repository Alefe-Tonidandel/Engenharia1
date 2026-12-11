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

#include "tipos.h"
#include "lote.h"

/**
 * @brief Regras da rede Bom-Preco definidas no Sprint 2
 * @details Todas as funcoes sao estaticas: a classe so serve para agrupar as
 *          regras e ser passada como parametro de template.
 */
struct RegrasPadrao {
    /// Gestor da rede e administrador cadastram produtos e definem preco
    static bool podeGerirCatalogo(Perfil p) {
        return p == Perfil::GestorRede || p == Perfil::Administrador;
    }
    /// Repositor e gerente registram a entrada de lotes na propria unidade
    static bool podeRegistrarEntrada(Perfil p) {
        return p == Perfil::RepositorEstoque || p == Perfil::GerenteUnidade;
    }
    /// Operador de caixa e gerente registram vendas na propria unidade
    static bool podeRegistrarVenda(Perfil p) {
        return p == Perfil::OperadorCaixa || p == Perfil::GerenteUnidade;
    }
    /// Perfis que consultam o estoque, mas so da propria unidade
    static bool consultaSoPropriaUnidade(Perfil p) {
        return p == Perfil::RepositorEstoque || p == Perfil::GerenteUnidade;
    }
    /// Perfis que consultam o estoque de qualquer unidade (informando qual)
    static bool consultaQualquerUnidade(Perfil p) {
        return p == Perfil::GestorRede || p == Perfil::Administrador;
    }
    /**
     * @brief Ordem de baixa dos lotes numa venda: FEFO (vence primeiro, sai primeiro)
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
    /// true se o lote a entrou antes do lote b (empate: menor id primeiro)
    static bool saiAntes(const LoteEstoque& a, const LoteEstoque& b) {
        if (a.dataEntrada() == b.dataEntrada()) return a.id() < b.id();
        return a.dataEntrada() < b.dataEntrada();
    }
};

#endif
