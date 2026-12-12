# language: pt
Funcionalidade: Entrada de lotes no estoque
  Como repositor de estoque
  Quero registrar a chegada de lotes com a sua validade
  Para que o estoque da minha unidade fique correto

  Contexto:
    Dado que hoje é 26/10/2026
    E os usuários da rede estão cadastrados
    E o produto "BP-1265" está cadastrado com custo de R$ 8,40 e preço de R$ 11,20

  Cenário: Repositor registra dois lotes do mesmo produto
    Dado que "Joana Reis" está operando o sistema
    Quando ela registra a entrada de 30 unidades de "BP-1265" com validade 30/10/2026
    E ela registra a entrada de 50 unidades de "BP-1265" com validade 05/11/2026
    Então a operação é concluída
    E a unidade 1 tem 80 unidades válidas de "BP-1265"
    E o lote 2 fica com saldo 50

  Cenário: Validade que já passou é recusada
    Dado que "Joana Reis" está operando o sistema
    Quando ela registra a entrada de 10 unidades de "BP-1265" com validade 20/10/2026
    Então a operação é recusada com o erro "ValidadeVencida"
    E a unidade 1 tem 0 unidades válidas de "BP-1265"

  Cenário: Quantidade zero é recusada
    Dado que "Joana Reis" está operando o sistema
    Quando ela registra a entrada de 0 unidades de "BP-1265" com validade 05/11/2026
    Então a operação é recusada com o erro "QuantidadeInvalida"

  Cenário: Produto que não existe é recusado
    Dado que "Joana Reis" está operando o sistema
    Quando ela registra a entrada de 10 unidades de "BP-0000" com validade 05/11/2026
    Então a operação é recusada com o erro "NaoEncontrado"

  Cenário: Gerente da unidade também registra entrada
    Dado que "Fernanda Alves" está operando o sistema
    Quando ela registra a entrada de 40 unidades de "BP-1265" com validade 05/11/2026
    Então a operação é concluída
    E a unidade 1 tem 40 unidades válidas de "BP-1265"

  Cenário: Operador de caixa não registra entrada
    Dado que "Pedro Alves" está operando o sistema
    Quando ele registra a entrada de 10 unidades de "BP-1265" com validade 05/11/2026
    Então a operação é recusada com o erro "AcessoNegado"
