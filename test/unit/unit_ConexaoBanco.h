#ifndef UNIT_CONEXAOBANCO_H
#define UNIT_CONEXAOBANCO_H

void unit_ConexaoBanco_instanciaUnica(void); // Singleton: sempre o mesmo objeto
void unit_ConexaoBanco_abrirCriaEsquema(void); // abrir cria as 4 tabelas
void unit_ConexaoBanco_fechar(void);          // fechar e usar o banco fechado
void run_unit_tests_ConexaoBanco(void);

#endif
