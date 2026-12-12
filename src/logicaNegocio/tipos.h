/**
 * @file tipos.h
 * @brief Tipos comuns do sistema: perfis, cod de erro e Resultado
 */
#ifndef TIPOS_H
#define TIPOS_H

#include <string>

/**
 * @brief Perfis de acesso da rede
 */
enum class Perfil { OperadorCaixa, RepositorEstoque, GerenteUnidade,
                    GestorRede, Administrador };

/**
 * @brief Possiveis erros das operacoes (um codigo por regra de negocio)
 */
enum class Erro { Nenhum, CampoVazio, Duplicado, QuantidadeInvalida,
                  CustoInvalido, PrecoAbaixoDoCusto, ValidadeVencida,
                  ProdutoSemPreco, NaoEncontrado, EstoqueInsuficiente,
                  UnidadeNaoInformada, AcessoNegado, FalhaPersistencia,
                  PeriodoInvalido };

/**
 * @brief Resultado de uma operacao dos servicos
 * @details Toda operacao devolve o valor, o codigo de erro e uma mensagem
 *          para mostrar ao usuario, em vez de lancar excecao. Struct simples:
 *          a copia gerada pelo compilador ja e correta.
 * @tparam T tipo do valor devolvido em caso de sucesso
 */
template <typename T>
struct Resultado {
    T           valor;    ///< valor devolvido (so tem sentido se ok())
    Erro        erro;     ///< Erro::Nenhum em caso de sucesso
    std::string mensagem; ///< motivo da falha, para mostrar ao usuario

    /// Resultado vazio, sem erro
    Resultado() : valor(), erro(Erro::Nenhum), mensagem() {}
    /// @return true se a operacao deu certo
    bool ok() const { return erro == Erro::Nenhum; }

    /**
     * @brief Resultado de sucesso
     * @param v valor devolvido
     * @return resultado sem erro com o valor v
     */
    static Resultado sucesso(const T& v) {
        Resultado r; r.valor = v; return r;
    }
    /**
     * @brief Resultado de falha
     * @param e   codigo do erro
     * @param msg mensagem para o usuario
     * @return resultado com o erro e a mensagem
     */
    static Resultado falha(Erro e, const std::string& msg) {
        Resultado r; r.erro = e; r.mensagem = msg; return r;
    }
};

#endif
