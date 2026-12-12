/**
 * @file apresentacao_global.h
 * @brief Macro de exportacao/importacao de simbolos da biblioteca apresentacao
 * @details Usa as macros do Qt (Q_DECL_EXPORT/Q_DECL_IMPORT). O CMake define
 *          APRESENTACAO_BUILD ao compilar a propria DLL.
 */
/**
 * @def APRESENTACAO_API
 * @brief Marca um simbolo publico de apresentacao.dll (dllexport ao compilar a
 *        biblioteca, dllimport para quem a usa)
 */
#ifndef APRESENTACAO_GLOBAL_H
#define APRESENTACAO_GLOBAL_H

#include <QtCore/qglobal.h>

#ifdef APRESENTACAO_BUILD
#  define APRESENTACAO_API Q_DECL_EXPORT
#else
#  define APRESENTACAO_API Q_DECL_IMPORT
#endif

#endif
