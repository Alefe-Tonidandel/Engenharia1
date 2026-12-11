/**
 * @file logica_global.h
 * @brief Macro de exportacao/importacao de simbolos da biblioteca logicaNegocio
 * @details Ao compilar a propria DLL o CMake define LOGICANEGOCIO_BUILD e os
 *          simbolos marcados com LOGICA_API sao exportados (dllexport). Quem
 *          usa a biblioteca (acessoDados, apresentacao, app e testes) recebe
 *          os mesmos simbolos como importados (dllimport). Fora do Windows a
 *          macro so garante visibilidade padrao.
 */
/**
 * @def LOGICA_API
 * @brief Marca um simbolo publico de logicaNegocio.dll (dllexport ao compilar a
 *        biblioteca, dllimport para quem a usa)
 */
#ifndef LOGICA_GLOBAL_H
#define LOGICA_GLOBAL_H

#if defined(_WIN32) || defined(__CYGWIN__)
#  ifdef LOGICANEGOCIO_BUILD
#    define LOGICA_API __declspec(dllexport)
#  else
#    define LOGICA_API __declspec(dllimport)
#  endif
#else
#  define LOGICA_API __attribute__((visibility("default")))
#endif

#endif
