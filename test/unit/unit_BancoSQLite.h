#ifndef UNIT_BANCOSQLITE_H
#define UNIT_BANCOSQLITE_H

void unit_BancoSQLite_semConexao(void);     // criar sem abrir a conexao falha
void unit_BancoSQLite_persistencia(void);   // grava, fecha, reabre e confere tudo
void unit_BancoSQLite_identityMap(void);    // mesma linha = mesmo objeto
void unit_BancoSQLite_erroDeGravacao(void); // chave duplicada vira ErroPersistencia
void unit_BancoSQLite_transacao(void);      // desfazer volta ao que esta gravado
void unit_BancoSQLite_servicos(void);       // servicos funcionando sobre o SQLite
void run_unit_tests_BancoSQLite(void);

#endif
