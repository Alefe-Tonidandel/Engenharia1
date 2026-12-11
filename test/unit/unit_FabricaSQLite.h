#ifndef UNIT_FABRICASQLITE_H
#define UNIT_FABRICASQLITE_H

void unit_FabricaSQLite_familia(void);       // criarBanco devolve BancoSQLite
void unit_FabricaSQLite_conexao(void);       // abre no construtor e fecha no fim
void unit_FabricaSQLite_dadosIniciais(void); // carga inicial do banco vazio
void run_unit_tests_FabricaSQLite(void);

#endif
