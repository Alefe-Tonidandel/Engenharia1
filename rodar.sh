#!/bin/bash
# compila, roda os testes e abre o Bom-Preço
set -e
cd "$(dirname "$0")"
cmake -S . -B build -G Ninja > /dev/null
cmake --build build
QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure -Q
echo "Todos os testes passaram."
./build/bin/bompreco