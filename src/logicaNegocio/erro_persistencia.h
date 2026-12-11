/**
 * @file erro_persistencia.h
 * @brief Excecao lancada pelas implementacoes de Banco quando a gravacao falha
 */
#ifndef ERRO_PERSISTENCIA_H
#define ERRO_PERSISTENCIA_H

#include <stdexcept>
#include <string>
#include "logica_global.h"

/**
 * @brief Falha ao ler ou gravar no armazenamento (ex.: erro do SQLite)
 * @details Faz parte do contrato da interface Banco: as implementacoes lancam
 *          esta excecao e os servicos a convertem em Erro::FalhaPersistencia,
 *          desfazendo a transacao quando houver uma aberta.
 */
class LOGICA_API ErroPersistencia : public std::runtime_error {
public:
    /// @param mensagem descricao do erro (vai para Resultado::mensagem)
    explicit ErroPersistencia(const std::string& mensagem);
    ~ErroPersistencia() override; ///< destrutor (fora da classe: ancora a vtable na DLL)
};

#endif
