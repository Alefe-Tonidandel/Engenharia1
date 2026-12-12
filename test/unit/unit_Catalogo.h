#ifndef UNIT_CATALOGO_H
#define UNIT_CATALOGO_H

void unit_Catalogo_folha(void);            // ItemCatalogo sozinho
void unit_Catalogo_composto(void);         // totais somados em varios niveis
void unit_Catalogo_subcategoria(void);     // subcategoria e criada uma vez so
void unit_Catalogo_consultarCatalogo(void); // arvore montada pelo servico
void unit_Catalogo_codigo(void);           // codigo do produto na folha
void run_unit_tests_Catalogo(void);

#endif
