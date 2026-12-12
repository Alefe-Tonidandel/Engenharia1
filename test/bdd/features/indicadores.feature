# language: pt
Funcionalidade: Indicadores (KPIs) da unidade
  Como gerente da unidade ou gestor da rede
  Quero ver a taxa de ruptura, os perecíveis vencidos, o lucro e o giro de estoque
  Para acompanhar os objetivos do sistema definidos na Especificação de Requisitos

  Contexto:
    Dado que hoje é 26/10/2026
    E o banco tem os dados iniciais da rede
    E que "Pedro Alves" está operando o sistema
    E que hoje é 28/10/2026
    E ele vende 2 unidades de "BP-1265"
    E que hoje é 31/10/2026
    E ele vende 2 unidades de "BP-1265"
    E ele vende 40 unidades de "BP-1265"

  Cenário: Gerente vê os quatro KPIs da própria unidade
    Dado que "Fernanda Alves" está operando o sistema
    Quando ela consulta os indicadores de 26/10/2026 a 31/10/2026
    Então a operação é concluída
    E a taxa de ruptura é 25,0%
    E há 28 unidades vencidas, com custo de R$ 235,20
    E o valor vendido é R$ 492,80
    E o lucro é R$ 123,20 com margem de 25,0%
    E o giro de estoque é 0,28

  Cenário: O período escolhido limita as vendas
    Dado que "Fernanda Alves" está operando o sistema
    Quando ela consulta os indicadores de 31/10/2026 a 31/10/2026
    Então o valor vendido é R$ 470,40

  Cenário: Antes do vencimento não há perecíveis vencidos
    Dado que hoje é 29/10/2026
    E que "Fernanda Alves" está operando o sistema
    Quando ela consulta os indicadores de 26/10/2026 a 29/10/2026
    Então há 0 unidades vencidas, com custo de R$ 0,00

  Cenário: Gestor precisa informar a unidade
    Dado que "Rafael Lima" está operando o sistema
    Quando ele consulta os indicadores de 26/10/2026 a 31/10/2026
    Então a operação é recusada com o erro "UnidadeNaoInformada"

  Cenário: Gestor vê os indicadores de outra unidade
    Dado que "Rafael Lima" está operando o sistema
    Quando ele consulta os indicadores da unidade 2 de 26/10/2026 a 31/10/2026
    Então a operação é concluída
    E a taxa de ruptura é 100,0%
    E o valor vendido é R$ 0,00

  Cenário: Gerente não vê outra unidade
    Dado que "Fernanda Alves" está operando o sistema
    Quando ela consulta os indicadores da unidade 2 de 26/10/2026 a 31/10/2026
    Então a operação é recusada com o erro "AcessoNegado"

  Cenário: Período com o fim antes do início é recusado
    Dado que "Fernanda Alves" está operando o sistema
    Quando ela consulta os indicadores de 31/10/2026 a 26/10/2026
    Então a operação é recusada com o erro "PeriodoInvalido"

  Cenário: Operador de caixa não vê os indicadores
    Quando ele consulta os indicadores de 26/10/2026 a 31/10/2026
    Então a operação é recusada com o erro "AcessoNegado"
