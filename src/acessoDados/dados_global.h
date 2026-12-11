/**
 * @file dados_global.h
 * @brief Macro de exportacao/importacao de simbolos da biblioteca acessoDados
 * @details O CMake define ACESSODADOS_BUILD ao compilar a propria DLL
 *          (dllexport); os demais componentes importam (dllimport).
 */
/**
 * @def DADOS_API
 * @brief Marca um simbolo publico de acessoDados.dll (dllexport ao compilar a
 *        biblioteca, dllimport para quem a usa)
 */
#ifndef DADOS_GLOBAL_H
#define DADOS_GLOBAL_H

#if defined(_WIN32) || defined(__CYGWIN__)
#  ifdef ACESSODADOS_BUILD
#    define DADOS_API __declspec(dllexport)
#  else
#    define DADOS_API __declspec(dllimport)
#  endif
#else
#  define DADOS_API __attribute__((visibility("default")))
#endif

#endif
