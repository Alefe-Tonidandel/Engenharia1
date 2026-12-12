# language: pt
Funcionalidade: Venda pelo lote que vence primeiro
  Como operador de caixa
  Quero registrar as vendas da minha unidade
  Para que o estoque saia primeiro dos lotes que vencem antes

  Contexto:
    Dado que hoje é 26/10/2026
    E os usuários da rede estão cadastrados
    E o produto "BP-1265" está cadastrado com custo de R$ 8,40 e preço de R$ 11,20
    E existe um lote de 30 unidades de "BP-1265" na unidade 1 com validade 30/10/2026
    E existe um lote de 50 unidades de "BP-1265" na unidade 1 com validade 05/11/2026

  Cenário: Venda baixa primeiro o lote que vence antes
    Dado que "Pedro Alves" está operando o sistema
    Quando ele vende 2 unidades de "BP-1265"
    Então a operação é concluída
    E a venda tem valor total de R$ 22,40
    E o lote 1 fica com saldo 28
    E o lote 2 fica com saldo 50

  Cenário: Venda maior que um lote usa o lote seguinte
    Dado que "Pedro Alves" está operando o sistema
    Quando ele vende 35 unidades de "BP-1265"
    Então a operação é concluída
    E a venda tem valor total de R$ 392,00
    E o lote 1 fica com saldo 0
    E o lote 2 fica com saldo 45

  Cenário: Lote vencido não é vendido
    Dado que hoje é 31/10/2026
    E que "Pedro Alves" está operando o sistema
    Quando ele vende 2 unidades de "BP-1265"
    Então a operação é concluída
    E o lote 1 fica com saldo 30
    E o lote 2 fica com saldo 48

  Cenário: Venda maior que o estoque válido é recusada
    Dado que hoje é 31/10/2026
    E que "Pedro Alves" está operando o sistema
    Quando ele vende 60 unidades de "BP-1265"
    Então a operação é recusada com o erro "EstoqueInsuficiente"
    E o total de vendas registradas é 0
    E o lote 2 fica com saldo 50

  Cenário: Produto sem preço não é vendido
    Dado que o produto "BP-0999" está cadastrado com custo de R$ 6,80
    E existe um lote de 10 unidades de "BP-0999" na unidade 1 com validade 05/11/2026
    E que "Pedro Alves" está operando o sistema
    Quando ele vende 1 unidade de "BP-0999"
    Então a operação é recusada com o erro "ProdutoSemPreco"

  Cenário: Caixa de outra unidade não vende o estoque da unidade 1
    Dado que "Lucas Melo" está operando o sistema
    Quando ele vende 1 unidade de "BP-1265"
    Então a operação é recusada com o erro "EstoqueInsuficiente"

  Cenário: Repositor não pode vender
    Dado que "Joana Reis" está operando o sistema
    Quando ela vende 1 unidade de "BP-1265"
    Então a operação é recusada com o erro "AcessoNegado"
