# Bom-Preço — Engenharia de Software

Grupo: Álefe Vitor, Barbara Couto Alem e Guilherme Zarattini
O Bom-Preço é um sistema de uma rede de supermercados que controla o estoque por lote e vende sempre o lote que vence primeiro(FEFO). Cadastra produtos e preços, registra entradas, registra vendas, consult ao estoque de cada unidade de calcula os indicadores da rede(KPIs).
Feito em `C++`, `Qt6`, banco `SQLite`, em `3 camadas entregues como DLLs` e `teste automatizados` (unitário, funcional, BDD e GUI).

## Funcionalidades
A janela tem uma aba por tarefa e cada usuário só vê o que o perfil dele permite. 
Não temos tela de login, então temos "Operando como" no topo, que define qual usuário vai usar o sistema 

## Regras de negócio
`FEFO` -> a venda baixa primeiro o lote mais proximo do ventimento, se não tiver o suficiente, completa com o próximo.
`Lotes vencidos` -> Não são vendidos e não contam como estoque válido
`Preço padrao maior que o custo e sem preço não é vendido`
`Código não se repete`
`Quantidades devem ser maiores que zero`
`Permissões:` Gestor e Adm cadastratm produtos e preços; repositos e gerente registram entradas; operador e gerente vendem; gerente, gestor e adm veem os indicadores.
Cada regra recusada devolve uma mensagem de erro (AcessoNegado, EstoqueInsuficiente, PrecoAbaixoDoCusto, ValidadeVencida, ProdutoSemPreco, Duplicado, PeriodoInvalido)

## Indicaroes (KPIs)
Calculados por unidade e em um periodo escolhido
`Taxa de ruptura` -> produtos com estoque válido zero / produtos do catálogo
`Vencidos` -> unidades em lotes vencidos e seus custos
`Valor vendido` -> soma das vendas do periodo
`Custo vendido (CMV)` -> quantidade vendida x custo do produto
`Lucro e margem` -> lucro = vendido - CMV. Margem = lucro / vendido
`Estoque médio` -> estoque inicial + final / 2, preço de custo
`Giro`-> CMV / estoque médio

## Arquitetura
O sistema é dividido em camadas, cada uma em uma biblioteca finamica e as dependendas apontam para a logica de negocio
`aplicação.h` -> aplicacao.dll, telas QT(.ui)
`interface_grafica.h` -> apresentacao.dll, fabricas (logicaNegocio.dll) 

Nenhuma camada cria objetos de outra.
Só interfaces fora das DLLs. Só incluem cabeçalhos de interface e as da lógica. Os diagramas do Doxygen mostram isso

## Padrões de projeto
`Abstract Factory`-> A interface `fabrica` cria tudo que o sistema precisa. Os serviços de uma familia sempre usam o banco da mesma faimia, nada se mistura.
`Factory Method` -> Cada dll tem suas funções criadoras, pra ninguem precisar incluir as classes concretas. No Doxygen das fabricas e dos testes funcionais só mostram interfaces.
`Singleton` -> `conexaoBanco` é a unica conexão com o arquivo ´bompreco.db´
`Composite` -> A consulta de estoque é uma arvore, quem usa trata todos os nívies do mesmo jeito.
`Data Mapper` -> Uma classe que traduz entre os objetos do sistema e as linhas do banco
`Inversão de controle` -> Os serviços perguntam a classe Regras e a aplicação escolhe 
`Handle/Body` -> Classe é dividida em 2: o handle (oq o codigo usa) e o body (onde ficam os dados). Usado nas classes que guardam estado e são copiadas

## Testes 
`Unitários` -> cada classe concreta sozinha, no padrao unit_<classe>_<metodo>
`Funcionais` -> os cenários da sprint 2
`BDD` -> as histórias de usuário
`GUI` -> abrea as telas, digita e clica e confere a tela e o banco

Para rodar todos os testes: `QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure`


## Compilar
```Ubundo/WSL:
chmod +x rodar.sh    # só na primeira vez
./rodar.sh

Windows:
set QT=C:\Qt\6.8.0\mingw_64
set PATH=C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;%QT%\bin;%PATH%

cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=%QT%
cmake --build build
set QT_QPA_PLATFORM=offscreen
ctest --test-dir build --output-on-failure
set QT_QPA_PLATFORM=
build\bin\bompreco.exe
```
## Documentação
```
doxygen Doxyfile 
wslview docs/html/index.html 
```