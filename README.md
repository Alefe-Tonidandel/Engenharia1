# Bom-Preço — Engenharia de Software

Controle de estoque e vendas por lote, em C++17 / Qt 6, organizado em três
camadas: `bompreco.exe` + `logicaNegocio.dll`, `acessoDados.dll` e
`apresentacao.dll`. A arquitetura está descrita em `doc/mainpage.dox`.

## Estrutura

```
src/logicaNegocio   interfaces, entidades e serviços      -> logicaNegocio.dll
src/acessoDados     Banco em memória e SQLite, mappers     -> acessoDados.dll
src/apresentacao    telas Qt (ui/*.ui, Qt Designer)        -> apresentacao.dll
                    e o controlador da sessão
src/app             main + fábrica concreta                -> bompreco.exe
test/unit           testes unitários
test/funcional      testes funcionais
test/bdd            aceitação BDD: features/*.feature (Gherkin pt-BR) + passos em QTest
test/gui            aceitação da interface com QTest (clica e digita nas telas)
```

## Compilar

**Qt Creator:** abra o `CMakeLists.txt` da raiz com o kit *Desktop Qt 6 MinGW 64-bit*.

**Linha de comando (Windows, com Qt 6 MinGW):**

```bat
set PATH=C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;C:\Qt\6.12.0\mingw_64\bin;%PATH%
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=C:/Qt/6.12.0/mingw_64
cmake --build build
ctest --test-dir build --output-on-failure
build\bin\bompreco.exe
```

**Linux:** `sudo apt install cmake ninja-build qt6-base-dev libqt6sql6-sqlite`, depois os mesmos
comandos `cmake`/`ctest` (sem o `set PATH`).

O executável e as três DLLs ficam juntos em `build/bin`. Na primeira execução
o app cria `bompreco.db` (SQLite) ao lado do executável, com os dados de
demonstração. Não há login: na janela, o campo "Operando como" escolhe o
usuário (e o perfil) que está usando o sistema. Para gerar a
documentação: `cmake --build build --target docs` (saída em `docs/html`).

## Testes e documentação

`ctest --test-dir build --output-on-failure` roda as quatro suítes:
unitários, funcionais, BDD (cenários de `test/bdd/features`) e GUI (QTest,
sem monitor). Para ver os cenários BDD um a um: `build/bin/bdd_testes -v1`.

A documentação Doxygen cobre todo o código de `src/` com `EXTRACT_ALL = NO`:
cada classe, método e parâmetro público está documentado, e o CI reprova
o push se o Doxygen emitir qualquer aviso.

## Fluxo de trabalho (GitFlow)

`feature/*` saem de `develop` e voltam por PR; cada entrega passa por
`release/*`, é mesclada em `master` com tag e volta para `develop`.
