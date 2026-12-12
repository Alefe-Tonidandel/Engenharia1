/**
 * @file aplicacao_global.h
 * @brief Macro de exportacao/importacao de simbolos da biblioteca aplicacao
 * @details Ao compilar a propria DLL o CMake define APLICACAO_BUILD e os
 *          simbolos marcados com APLICACAO_API sao exportados (dllexport).
 *          Quem usa a biblioteca (o executavel e os testes) recebe os mesmos
 *          simbolos como importados (dllimport). Fora do Windows a macro so
 *          garante visibilidade padrao.
 */
/**
 * @def APLICACAO_API
 * @brief Marca um simbolo publico de aplicacao.dll (dllexport ao compilar a
 *        biblioteca, dllimport para quem a usa)
 */
#ifndef APLICACAO_GLOBAL_H
#define APLICACAO_GLOBAL_H

#if defined(_WIN32) || defined(__CYGWIN__)
#  ifdef APLICACAO_BUILD
#    define APLICACAO_API __declspec(dllexport)
#  else
#    define APLICACAO_API __declspec(dllimport)
#  endif
#else
#  define APLICACAO_API __attribute__((visibility("default")))
#endif

#endif
