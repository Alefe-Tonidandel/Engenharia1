/**
 * @file erro_persistencia.cpp
 * @brief Implementacao de ErroPersistencia
 */
#include "erro_persistencia.h"

ErroPersistencia::ErroPersistencia(const std::string& mensagem)
    : std::runtime_error(mensagem) {}

ErroPersistencia::~ErroPersistencia() {}
