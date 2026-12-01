/**
 * @file unit_HandleBody.h
 * @brief Testes unitarios do template Handle/Body (Sprint 8)
 * @details Baseado no main.cpp fornecido pelo professor: conta handles e corpos
 *          criados/destruidos e confere o compartilhamento do corpo.
 */
#ifndef UNIT_HANDLEBODY_H
#define UNIT_HANDLEBODY_H

// template aplicado a interface System do professor
void unit_HandleBody_System_construtor(void);
void unit_HandleBody_System_copyConstrutor(void);
void unit_HandleBody_System_operatorAtribuicao(void);
void unit_HandleBody_System_autoAtribuicao(void);
void unit_HandleBody_System_destrutor(void);
void unit_HandleBody_System_main(void);           // roteiro do main.cpp do professor

// template aplicado as classes do Bom-Preco
void unit_HandleBody_classesConcretas(void);      // copia/atribuicao/destrutor em todas
void unit_HandleBody_compartilhamento(void);      // alteracao numa copia aparece na outra
void unit_HandleBody_semVazamento(void);          // cenario completo nao deixa corpo vivo
void unit_HandleBody_fabrica(void);               // objetos da fabrica liberam os corpos

void run_unit_tests_HandleBody(void);

#endif
