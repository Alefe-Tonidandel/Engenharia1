#ifndef UNIT_SERVICOAUTENTICACAO_H
#define UNIT_SERVICOAUTENTICACAO_H

void unit_ServicoAutenticacao_hash(void);      // deterministico e depende do login
void unit_ServicoAutenticacao_entrar(void);    // login certo abre a sessao
void unit_ServicoAutenticacao_recusas(void);   // vazio, senha errada, login inexistente
void run_unit_tests_ServicoAutenticacao(void);

#endif
