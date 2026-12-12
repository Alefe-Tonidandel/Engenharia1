# Bom-Preço — Engenharia de Software

Grupo: Álefe Vitor, Barbara Couto Alem e Guilherme Zarattini

O Bom-Preço é um sistema de uma rede de supermercados que controla o estoque por lote e vende sempre o lote que vence primeiro (FEFO). Cadastra produtos e preços, registra entradas, registra vendas, consulta o estoque de cada unidade e calcula os indicadores da rede (KPIs).\
Feito em `C++`, `Qt6`, banco `SQLite`, em `3 camadas entregues como DLLs` e `testes automatizados` (unitário, funcional, BDD e GUI).

## Funcionalidades
A janela tem uma aba por tarefa e cada usuário só vê o que o perfil dele permite.\
Não temos tela de login, então temos "Operando como" no topo, que define qual usuário vai usar o sistema.

## Regras de negócio
`FEFO` -> a venda baixa primeiro o lote mais próximo do vencimento; se não tiver o suficiente, completa com o próximo.\
`Lotes vencidos` -> não são vendidos e não contam como estoque válido.\
`Preço padrão` -> não pode ser menor que o custo, e produto sem preço não é vendido.\
`Código` -> não se repete.\
`Quantidades` -> devem ser maiores que zero.\
`Permissões` -> gestor e adm cadastram produtos e preços; repositor e gerente registram entradas; operador e gerente vendem; gerente, gestor e adm veem os indicadores.

Cada regra recusada devolve uma mensagem de erro (AcessoNegado, EstoqueInsuficiente, PrecoAbaixoDoCusto, ValidadeVencida, ProdutoSemPreco, Duplicado, PeriodoInvalido).

## Indicadores (KPIs)
Calculados por unidade e em um período escolhido.\
`Taxa de ruptura` -> produtos com estoque válido zero / produtos do catálogo\
`Vencidos` -> unidades em lotes vencidos e seus custos\
`Valor vendido` -> soma das vendas do período\
`Custo vendido (CMV)` -> quantidade vendida x custo do produto\
`Lucro e margem` -> lucro = vendido - CMV; margem = lucro / vendido\
`Estoque médio` -> (estoque inicial + estoque final) / 2, a preço de custo\
`Giro` -> CMV / estoque médio

## Arquitetura
O sistema é dividido em camadas, cada uma em uma biblioteca dinâmica (DLL), e as dependências apontam para a lógica de negócio.\
`logicaNegocio.dll` -> interfaces, entidades, serviços e regras (não depende de nenhuma outra)\
`acessoDados.dll` -> banco SQLite, Data Mappers e a conexão\
`apresentacao.dll` -> telas Qt (.ui); o cabeçalho público é o `interface_grafica.h`\
`aplicacao.dll` -> fábricas e regras escolhidas; o cabeçalho público é o `aplicacao.h`\
`bompreco` (exe) -> só inclui `aplicacao.h` e `interface_grafica.h`

Nenhuma camada cria objetos de outra.\
Só interfaces fora das DLLs: o exe e os testes funcionais, BDD e de GUI só incluem cabeçalhos de interface. Os diagramas do Doxygen mostram isso.

## Padrões de projeto
`Abstract Factory` -> a interface `Fabrica` cria tudo o que o sistema precisa. Temos duas famílias: `FabricaSQLite` (programa) e `FabricaMemoria` (testes). Os serviços de uma família sempre usam o banco da mesma família, nada se mistura.\
`Factory Method` -> cada DLL tem suas funções criadoras (`novaFabricaSQLite`, `novaJanelaPrincipal`, `novoBancoSQLite`...), pra ninguém precisar incluir as classes concretas. No Doxygen, os diagramas das fábricas e dos testes funcionais só mostram interfaces.\
`Singleton` -> `ConexaoBanco` é a única conexão com o arquivo `bompreco.db`.\
`Composite` -> a consulta de estoque é uma árvore (unidade -> categoria -> produto); quem usa trata todos os níveis do mesmo jeito, e cada categoria soma os filhos.\
`Data Mapper` -> uma classe por tabela que traduz entre os objetos do sistema e as linhas do banco (`MapperProduto`, `MapperLote`, `MapperVenda`, `MapperUsuario`).\
`Inversão de controle` -> os serviços perguntam à classe `Regras` e a aplicação escolhe qual usar, em `regras_aplicacao.h` (`RegrasPadrao` = FEFO, `RegrasSaidaFIFO` = FIFO).\
`Handle/Body` -> a classe é dividida em 2: o handle (o que o código usa) e o body (onde ficam os dados). Usado nas classes que guardam estado e são copiadas.

## Testes
`Unitários` -> cada classe concreta sozinha, no padrão unit_\<classe\>_\<metodo\>\
`Funcionais` -> os cenários da sprint 2\
`BDD` -> as histórias de usuário\
`GUI` -> abre as telas, digita, clica e confere a tela e o banco

Para rodar todos os testes:
```bash
QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure
```

## Compilar
Ubuntu/WSL:
```bash
chmod +x rodar.sh    # só na primeira vez
./rodar.sh
```

Windows:
```bat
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
```bash
doxygen Doxyfile
wslview docs/html/index.html
```
