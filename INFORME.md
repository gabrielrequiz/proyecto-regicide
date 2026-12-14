# Informe Técnico — Implementación de Regicide en Consola (C++17)

**Asignatura:** Computación I (CI-2125) — Universidad Simón Bolívar  
**Integrantes:**
* Gabriel José Requiz Ochoa (`24-10169`)
* Gabriel Cuccia (`23-10106`)
* José Salcedo (`24-10039`)

---

## 1. Filosofía de Ataque al Problema

Para construir una versión jugable y fiel a las reglas de *Regicide* en terminal, abordamos el desarrollo de forma **incremental y centrada en el flujo de estados**:

1. **Separación entre estado del juego y reglas de turno:** Antes de escribir código, modelamos la partida como una máquina de estados finitos: preparación del castillo (12 jefes ordenados por jerarquía), fase de ataque del jugador, activación de poderes por palo, evaluación de derrota/impacto exacto del enemigo y fase de defensa mediante descarte.
2. **Prototipado mínimo jugable primero:** Empezamos implementando el ciclo básico de ataque y daño con una sola carta para validar que el flujo de turnos terminara correctamente en victoria o derrota, antes de añadir reglas compuestas como los combos, los compañeros animales (Ases) y los comodines del modo solitario.
3. **Prioridad en la portabilidad:** Decidimos trabajar exclusivamente con la biblioteca estándar de C++17 y secuencias de escape ANSI para evitar dependencias gráficas externas que complicaran la compilación en distintos entornos Linux.

---

## 2. Arquitectura del Proyecto y Semántica de los Módulos

El proyecto está organizado en `src/regicide.cpp` mediante bloques funcionales desacoplados por responsabilidad:

* **Estructuras de Datos del Dominio (`struct Carta`, `struct Enemigo`):**
  * `Carta` encapsula la unidad básica del juego mediante tres atributos: `palo` (`"Picas"`, `"Corazones"`, `"Treboles"`, `"Diamantes"` o `"Comodin"`), `nombre` (`"A"`, `"2"`..`"10"`, `"J"`, `"Q"`, `"K"`, `"JOKER"`) y `valor` numérico de ataque/defensa.
  * `Enemigo` representa a cada jefe del castillo componiendo una `Carta` con su estado mutable de combate (`vida`, `vidaMax` y `ataque`).
* **Gestión de Mazos y Jerarquía (`prepararCastillo`, `robarCartas`, `sacarSiguienteEnemigo`):**
  * `prepararCastillo` separa las figuras de la baraja mezclada en tres pilas independientes (`castilloJacks`, `castilloReinas`, `castilloReyes`) para garantizar el orden estricto de aparición (4 Jotas con 20 de vida/10 de ataque $\to$ 4 Reinas con 30/15 $\to$ 4 Reyes con 40/20).
  * `robarCartas` administra la transferencia desde la `taberna` hacia `manojugador` respetando el límite máximo de 8 cartas del modo solitario.
  * `sacarSiguienteEnemigo` extrae el siguiente jefe disponible en orden jerárquico y retorna `false` cuando el castillo queda vacío (condición de victoria).
* **Validación de Reglas y Entrada (`leerOpcion`, `validarJugada`):**
  * `leerOpcion` protege el flujo estándar (`std::cin`) limpiando banderas de error y descartando entradas no numéricas para evitar bucles infinitos.
  * `validarJugada` verifica la legalidad de la combinación elegida antes de ejecutarla: acepta cartas individuales, parejas con un Compañero Animal (`A`) o combos de cartas del mismo valor cuya suma total no supere `10`.
* **Capa de Presentación en Terminal (`simboloPalo`, `colorPalo`, `mostrarEnemigoASCII`, `mostrarManoASCII`):**
  * Traduce el estado lógico de las estructuras a cartas dibujadas con bordes ASCII, símbolos Unicode (`♠`, `♥`, `♦`, `♣`) y colores ANSI (`ROJO`, `VERDE`, `AMARILLO`, `CIAN`, `GRIS`) para distinguir palos, vida restante del jefe y escudo acumulado.
* **Motor Principal de Combate (`main`):**
  * Coordina el bucle principal de la partida: aplica inmunidad del jefe a los poderes de su propio palo, resuelve los efectos (curación desde el descarte con Corazones, robo con Diamantes, daño doble con Tréboles y reducción de ataque con Picas), verifica si el daño fue exacto (`vida == 0`, enviando al enemigo al tope de la taberna) o excedente (`vida < 0`, enviándolo al descarte), y gestiona los comodines (`comodines = 2`) y el descarte defensivo.

---

## 3. Patrones de Diseño y Abstracciones Aprendidas

Durante el desarrollo aplicamos varias abstracciones fundamentales de ingeniería de software:

1. **Composición de Estructuras:** En lugar de duplicar atributos de carta dentro de los jefes, `Enemigo` contiene internamente un miembro `Carta carta`, permitiendo reutilizar directamente las funciones de renderizado (`simboloPalo`, `colorPalo`) y reciclar al jefe derrotado dentro de `taberna` o `descarte`.
2. **Separación Modelo–Vista en Consola:** Las funciones de renderizado (`mostrarEnemigoASCII`, `mostrarManoASCII`) reciben sus parámetros por referencia constante (`const`), garantizando que la capa visual nunca modifique accidentalmente el estado de la partida.
3. **Contenedores Dinámicos con Semántica de Pila y Cola:** El uso de `std::vector<Carta>` permitió modelar tanto operaciones de pila (`push_back` / `pop_back` en el descarte y el castillo) como inserciones en el fondo de la taberna (`insert(taberna.begin(), ...)` al curar con Corazones).

---

## 4. Desafíos Encontrados

* **Orden de resolución de poderes y daño:** En *Regicide*, el efecto de Diamantes (robar cartas) y Corazones (barajar el descarte hacia la taberna) debe ocurrir *antes* de calcular el daño total (donde actúa Tréboles), y solo si el jefe no es inmune a ese palo. Ordenar esta secuencia sin perder el escudo acumulado de Picas entre turnos requirió estructurar cuidadosamente las variables de estado del turno.
* **Validación de combos y Compañeros Animales:** Permitir seleccionar múltiples índices en una misma jugada sin repetir la misma carta de la mano obligó a controlar índices duplicados y validar las restricciones de suma ($\le 10$) antes de extraer las cartas de `manojugador`.
* **Robustez frente a entradas inválidas:** Al leer opciones por consola, ingresar letras o caracteres especiales rompía el estado de `std::cin`; implementamos `leerOpcion()` con `cin.clear()` y `cin.ignore()` para estabilizar la interacción.

---

## 5. Limitaciones y Funcionalidades Pendientes

Si bien el juego es completamente funcional en modo solitario, existen aspectos que no fueron implementados o funcionan de forma parcial:

1. **Soporte exclusivo para 1 jugador (modo solitario):** El código implementa las reglas de 1 jugador (mano máxima de 8 cartas y 2 comodines que descartan y roban mano nueva), pero no contempla el modo cooperativo de 2 a 4 jugadores (límites de 7, 6 y 5 cartas ni turno rotativo entre participantes).
2. **Acoplamiento en un único archivo fuente:** Todo el código reside en `src/regicide.cpp` en lugar de estar dividido en archivos de cabecera (`.hpp`) y unidades de compilación separadas (`.cpp`).
3. **Dependencia del soporte de terminal:** La visualización correcta asume una terminal compatible con UTF-8 y códigos ANSI; en consolas sin soporte Unicode los símbolos de los palos pueden mostrarse deformados.
4. **Generador pseudoaleatorio clásico:** La mezcla utiliza `std::rand()` inicializado con `std::time(nullptr)` en lugar del motor moderno `<random>` (`std::mt19937` con `std::shuffle`).

---

## 6. Bibliografía y Referencias

* **Badger from Mars.** (2020). *Regicide — Official Rulebook (Solo & Cooperative Modes)*. Documentación de reglas base, jerarquía del castillo, poderes por palo y mecánica de impacto exacto.
* **Stroustrup, B.** (2018). *A Tour of C++* (2nd ed.). Addison-Wesley Professional. Referencia utilizada para el uso de contenedores de la STL (`std::vector`), paso por referencia constante y estándar C++17.
* **ISO/IEC 14882:2017.** *Programming Languages — C++17 Standard*. Especificación del lenguaje y biblioteca estándar empleada en la compilación.
* **Martin, R. C.** (2008). *Clean Code: A Handbook of Agile Software Craftsmanship*. Prentice Hall. Principios aplicados para nombrar funciones por intención y separar la validación de entrada de la lógica de juego.
