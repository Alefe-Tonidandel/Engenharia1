# language: pt
Funcionalidade: Consulta do estoque por categoria
  Como gerente da unidade ou gestor da rede
  Quero ver o estoque organizado em categorias e subcategorias
  Para saber o que está válido, vencido e abaixo do mínimo

  Contexto:
    Dado que hoje é 26/10/2026
    E o banco tem os dados iniciais da rede

  Cenário: Gerente vê a árvore da própria unidade
    Dado que "Fernanda Alves" está operando o sistema
    Quando ela consulta o estoque
    Então a operação é concluída
    E a categoria "Unidade 1" mostra 220 unidades válidas
    E a categoria "Graos" mostra 100 unidades válidas
    E "Feijao preto 1 kg" aparece abaixo do mínimo
    E "Leite integral 1 L" aparece abaixo do mínimo

  Cenário: Lote vencido aparece separado
    Dado que hoje é 31/10/2026
    E que "Fernanda Alves" está operando o sistema
    Quando ela consulta o estoque
    Então a categoria "Hortifruti" mostra 50 unidades válidas
    E a categoria "Hortifruti" mostra 30 unidades vencidas

  Cenário: Gerente não consulta outra unidade
    Dado que "Fernanda Alves" está operando o sistema
    Quando ela consulta o estoque da unidade 2
    Então a operação é recusada com o erro "AcessoNegado"

  Cenário: Gestor precisa informar a unidade
    Dado que "Rafael Lima" está operando o sistema
    Quando ele consulta o estoque
    Então a operação é recusada com o erro "UnidadeNaoInformada"

  Cenário: Gestor consulta qualquer unidade
    Dado que "Rafael Lima" está operando o sistema
    Quando ele consulta o estoque da unidade 1
    Então a operação é concluída
    E a categoria "Unidade 1" mostra 220 unidades válidas

  Cenário: Operador de caixa não consulta o estoque
    Dado que "Pedro Alves" está operando o sistema
    Quando ele consulta o estoque
    Então a operação é recusada com o erro "AcessoNegado"
