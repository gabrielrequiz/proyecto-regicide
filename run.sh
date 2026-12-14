#!/usr/bin/env bash
set -e

if [[ "$1" == "--help" || "$1" == "-h" ]]; then
  echo "Uso: ./run.sh [OPCIONES]"
  echo ""
  echo "Ejecuta la implementacion en consola del juego de cartas Regicide (modo solitario)."
  echo ""
  echo "Opciones:"
  echo "  -h, --help    Muestra este mensaje de ayuda y sale."
  echo ""
  echo "Argumentos:"
  echo "  Este programa no requiere argumentos por linea de comandos; toda la interaccion"
  echo "  se realiza de forma interactiva mediante entradas numericas en la terminal."
  echo ""
  echo "Notas:"
  echo "  - Si el binario ./regicide no existe, ./run.sh ejecutara ./compile.sh automaticamente."
  echo "  - Requiere una terminal con soporte para codificacion UTF-8 y secuencias de color ANSI."
  exit 0
fi

if [[ $# -gt 0 ]]; then
  echo "Error: argumento desconocido '$1'. Usa ./run.sh --help para ver las opciones."
  exit 1
fi

if [[ ! -x "./regicide" ]]; then
  ./compile.sh
fi

./regicide
