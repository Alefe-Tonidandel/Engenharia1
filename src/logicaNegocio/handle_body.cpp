/**
 * @file handle_body.cpp
 * @brief Definicao dos contadores de debug do template Handle/Body
 */
#include "handle_body.h"

#ifdef DEBUGING
LOGICA_API int numHandleCreated = 0;
LOGICA_API int numHandleDeleted = 0;
LOGICA_API int numBodyCreated = 0;
LOGICA_API int numBodyDeleted = 0;
#endif
