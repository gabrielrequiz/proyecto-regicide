#!/usr/bin/env bash
set -e

echo "Compilando Regicide..."
g++ -std=c++17 -Wall -Wextra -O2 src/regicide.cpp -o regicide
echo "Compilacion exitosa. Ejecuta ./run.sh para iniciar el juego."
