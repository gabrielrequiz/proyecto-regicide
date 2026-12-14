# Dependencias del Proyecto

Este proyecto está desarrollado íntegramente utilizando la biblioteca estándar de C++, por lo que no requiere manejadores de paquetes ni librerías externas de terceros.

## Herramientas y Entorno
* **Lenguaje:** C++ (Estándar ISO C++17)
* **Compilador:** GCC / Clang (`g++` con soporte para `-std=c++17`)
* **Sistema Operativo:** Linux (compatible con cualquier terminal con soporte UTF-8 y colores ANSI)

## Bibliotecas Estándar Utilizadas
* `<iostream>`: Entrada y salida estándar en consola.
* `<vector>`: Contenedores dinámicos para modelar los mazos (Taberna, Castillo, Descarte y Mano).
* `<string>`: Manejo de nombres de cartas, palos y códigos de color ANSI.
* `<algorithm>`: Ordenamiento de índices (`std::sort`) y búsqueda (`std::find`).
* `<set>`: Filtrado de palos únicos activados en combos y compañeros animales (`std::set`).
* `<cstdlib>` y `<ctime>`: Generación de semilla pseudoaleatoria (`srand`, `rand`, `time`) para el barajado.
