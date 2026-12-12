# language: pt
Funcionalidade: Catálogo de produtos e preço padrão
  Como gestor da rede
  Quero cadastrar produtos e definir o preço padrão
  Para que todas as unidades vendam pelo mesmo preço

  Contexto:
    Dado que os usuários da rede estão cadastrados

  Cenário: Produto novo entra no catálogo sem preço
    Dado que "Rafael Lima" está operando o sistema
    Quando ele cadastra o produto "BP-1265" "Tomate italiano (kg)" da categoria "Hortifruti" com custo de R$ 8,40 e estoque mínimo 20
    Então a operação é concluída
    E o produto "BP-1265" está no catálogo sem preço

  Cenário: Código repetido é recusado
    Dado que "Rafael Lima" está operando o sistema
    E o produto "BP-1265" está cadastrado com custo de R$ 8,40
    Quando ele cadastra o produto "BP-1265" "Outro tomate" da categoria "Hortifruti" com custo de R$ 9,00 e estoque mínimo 10
    Então a operação é recusada com o erro "Duplicado"

  Cenário: Gestor define o preço padrão
    Dado que "Rafael Lima" está operando o sistema
    E o produto "BP-1265" está cadastrado com custo de R$ 8,40
    Quando ele define o preço de "BP-1265" como R$ 11,20
    Então a operação é concluída
    E o preço de "BP-1265" é R$ 11,20

  Cenário: Preço abaixo do custo é recusado
    Dado que "Rafael Lima" está operando o sistema
    E o produto "BP-1265" está cadastrado com custo de R$ 8,40
    Quando ele define o preço de "BP-1265" como R$ 7,00
    Então a operação é recusada com o erro "PrecoAbaixoDoCusto"
    E o produto "BP-1265" está no catálogo sem preço

  Cenário: Operador de caixa não mexe no catálogo
    Dado que "Pedro Alves" está operando o sistema
    Quando ele cadastra o produto "BP-7777" "Sabão em pó" da categoria "Limpeza" com custo de R$ 2,00 e estoque mínimo 5
    Então a operação é recusada com o erro "AcessoNegado"
