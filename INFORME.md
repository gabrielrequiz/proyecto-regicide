# Informe Técnico — Implementación de Regicide en Consola (C++17)

**Asignatura:** Computación I (CI-2125) — Universidad Simón Bolívar  
**Integrantes:**
* Gabriel José Requiz Ochoa (`24-10169`)
* Gabriel Cuccia (`23-10106`)
* José Salcedo (`24-10039`)

---

## 1. Filosofía de Ataque al Problema

Para desarrollar una implementación jugable y fiel a las reglas oficiales de *Regicide* en consola Linux, abordamos el problema mediante una estrategia **incremental y orientada al flujo de estados**:

1. **Modelado como máquina de estados finitos:** Antes de escribir código, descompusimos una partida completa en fases bien delimitadas: inicialización de mazos y castillo, despliegue del enemigo activo, turno de ataque del jugador, resolución de poderes por palo, verificación de derrota o impacto exacto del jefe, y fase de defensa mediante descarte de cartas.
2. **Construcción por capas de complejidad:** Empezamos con un prototipo mínimo capaz de cargar una baraja, sacar un enemigo y restarle vida con una sola carta. Una vez verificado que el ciclo básico de victoria y derrota funcionaba sin errores de memoria, incorporamos las reglas avanzadas: combos de cartas de igual valor, parejas con Compañeros Animales (Ases), inmunidad de los jefes a su propio palo y los dos comodines exclusivos del modo solitario.
3. **Portabilidad y cero dependencias externas:** Decidimos construir toda la aplicación apoyándonos únicamente en la biblioteca estándar de C++17 y secuencias de escape ANSI. De este modo, el proyecto compila directamente con `g++` o `clang++` en cualquier terminal Linux sin requerir instalación de librerías gráficas ni gestores de paquetes externos.

---

## 2. Arquitectura del Proyecto y Semántica de los Módulos

El código fuente se encuentra en `src/regicide.cpp` y está estructurado en cinco bloques funcionales claramente diferenciados:

### 2.1. Diagrama de Flujo del Motor de Juego

    +-------------------------------------------------------------------+
    | 1. PREPARACIÓN (prepararCastillo)                                 |
    |    Baraja 52 cartas -> Separa J, Q, K -> Taberna (40 cartas)      |
    |    -> Roba mano inicial (8 cartas) + 2 Comodines                  |
    +---------------------------------+---------------------------------+
                                      |
                                      v
    +-------------------------------------------------------------------+
    | 2. DESPLIEGUE DE JEFE (sacarSiguienteEnemigo)                     |
    |    Orden estricto: 4 Jotas (20/10) -> 4 Reinas (30/15)            |
    |                    -> 4 Reyes (40/20). Si vacío -> VICTORIA       |
    +---------------------------------+---------------------------------+
                                      |
                                      v
    +-------------------------------------------------------------------+
    | 3. FASE DE ATAQUE Y PODERES (main + validarJugada)                |
    |    - Valida carta única, pareja con As o combo (suma <= 10)       |
    |    - Verifica inmunidad del jefe a su mismo palo                  |
    |    - Aplica poderes: Corazones (curar), Diamantes (robar),        |
    |      Tréboles (daño x2), Picas (escudo) o Comodín (nueva mano)    |
    +---------------------------------+---------------------------------+
                                      |
                      +---------------+---------------+
                      |                               |
              (vida <= 0)                     (vida > 0)
                      |                               |
                      v                               v
    +---------------------------------+ +-------------------------------+
    | 4A. ENEMIGO DERROTADO           | | 4B. DEFENSA DEL JUGADOR       |
    | - Si vida == 0: va al tope      | | - Daño = max(0, ataque-escudo)|
    |   de la taberna (impacto exacto)| | - Jugador descarta cartas con |
    | - Si vida < 0: va al descarte   | |   valor >= daño recibido      |
    | - Reinicia escudo y vuelve a 2  | | - Si no alcanza -> DERROTA    |
    +---------------------------------+ +-------------------------------+

### 2.2. Semántica de las Estructuras y Funciones

* **Estructuras de Datos del Dominio (`struct Carta`, `struct Enemigo`):**
  * `Carta` modela cada naipe mediante tres campos: `palo` (`"Picas"`, `"Corazones"`, `"Treboles"`, `"Diamantes"` o `"Comodin"`), `nombre` (`"A"`, `"2"`..`"10"`, `"J"`, `"Q"`, `"K"`, `"JOKER"`) y `valor` entero (1 para Ases, 2–10 para cartas numéricas, 10 para Jotas, 15 para Reinas y 20 para Reyes).
  * `Enemigo` representa al jefe activo componiendo una `Carta` con sus atributos dinámicos de combate: `vida`, `vidaMax` y `ataque`.
* **Gestión de Mazos y Jerarquía (`prepararCastillo`, `robarCartas`, `sacarSiguienteEnemigo`):**
  * `prepararCastillo` genera las 52 cartas estándar, las mezcla y separa las figuras en tres vectores independientes (`castilloJacks`, `castilloReinas`, `castilloReyes`) mientras coloca las 40 cartas restantes (Ases y del 2 al 10) en `taberna`. Esto garantiza que los jefes aparezcan siempre en orden creciente de dificultad (4 Jotas con 20 de vida/10 de ataque → 4 Reinas con 30/15 → 4 Reyes con 40/20).
  * `robarCartas` transfiere cartas desde el tope de `taberna` hacia `manojugador` deteniéndose automáticamente cuando se alcanza el límite de mano (`limiteMano = 8`) o cuando la taberna se queda sin cartas.
  * `sacarSiguienteEnemigo` extrae el siguiente jefe siguiendo la prioridad Jotas → Reinas → Reyes e inicializa sus puntos de vida y ataque. Devuelve `false` cuando los tres vectores están vacíos, disparando la condición de victoria.
* **Validación de Jugadas y Entrada (`leerOpcion`, `validarJugada`):**
  * `leerOpcion` encapsula la lectura desde `std::cin`; si el usuario ingresa texto o símbolos no numéricos, limpia las banderas de error (`cin.clear()`) y descarta el búfer (`cin.ignore()`), evitando bucles infinitos.
  * `validarJugada` recibe el subconjunto de cartas seleccionadas por el jugador y verifica las reglas de combinación antes de modificar el estado del juego: permite jugar cualquier carta individual, una pareja formada por un Compañero Animal (`"A"`) junto a otra carta (incluyendo otro As), o un combo de 2 a 4 cartas del mismo valor numérico cuya suma total sea menor o igual a `10` (`≤ 10`).
* **Capa de Renderizado en Consola (`simboloPalo`, `colorPalo`, `mostrarEnemigoASCII`, `mostrarManoASCII`):**
  * Traduce los datos internos a una interfaz visual en terminal usando marcos ASCII, símbolos Unicode (`♠`, `♥`, `♦`, `♣`) y códigos ANSI (`ROJO`, `VERDE`, `AMARILLO`, `CIAN`, `GRIS`) para mostrar en cada turno la vida del jefe, el escudo acumulado, el tamaño de los mazos y las cartas disponibles en mano.
* **Bucle Principal de Combate (`main`):**
  * Orquesta la partida completa. Evalúa qué palos fueron activados en la jugada (filtrando aquellos que coincidan con el palo del jefe por inmunidad), ejecuta los efectos en el orden correcto (primero Corazones y Diamantes, luego cálculo de daño con Tréboles y acumulación de escudo con Picas), comprueba si hubo impacto exacto (`vida == 0`, enviando el jefe al tope de `taberna`) y gestiona el uso de los `2` comodines solitarios y el descarte defensivo.

### 2.3. Correspondencia entre Reglas del Juego y el Código

| Elemento / Regla de Regicide | Representación en `src/regicide.cpp` | Comportamiento implementado |
| :--- | :--- | :--- |
| **Castillo (12 jefes)** | `castilloJacks`, `castilloReinas`, `castilloReyes` | 4 Jotas (20 HP / 10 ATK), 4 Reinas (30 HP / 15 ATK), 4 Reyes (40 HP / 20 ATK). |
| **Mano en modo solitario** | `manojugador` (`limiteMano = 8`) | Se roba hasta 8 cartas al inicio y al activar poder de Diamantes. |
| **Comodines (Solitario)** | `comodines = 2` (opción `0` en turno) | Descarta toda la mano actual y roba hasta 8 cartas nuevas sin atacar. |
| **Inmunidad del enemigo** | Comparación `palo != enemigoActual.carta.palo` | Bloquea el efecto del palo del jefe, aunque mantiene su valor numérico de daño. |
| **Impacto exacto** | `if (enemigoActual.vida == 0)` | El jefe derrotado se inserta al tope de `taberna` en vez de ir a `descarte`. |
| **Escudo de Picas** | `escudoEspadas` | Se acumula entre turnos contra el mismo jefe y se reinicia al derrotarlo. |

---

## 3. Patrones de Diseño y Abstracciones Aprendidas

Durante el desarrollo aplicamos varias abstracciones fundamentales de programación estructurada y orientada a objetos:

1. **Composición de Estructuras:** En lugar de repetir los atributos de palo y nombre dentro de `Enemigo`, decidimos incluir un atributo `Carta carta` dentro de su definición. Esto permitió reutilizar directamente las funciones visuales (`simboloPalo`, `colorPalo`) y devolver al jefe derrotado a `taberna` o `descarte` simplemente haciendo `push_back(enemigoActual.carta)`.
2. **Separación entre Lógica y Presentación:** Las funciones encargadas de dibujar la interfaz (`mostrarEnemigoASCII`, `mostrarManoASCII`) reciben todos sus parámetros como referencias constantes (`const`), asegurando que la vista solo lea el estado de la partida sin alterarlo accidentalmente.
3. **Modelado de Pilas y Colas sobre `std::vector`:** Utilizamos `std::vector<Carta>` con semántica de pila (`back()` y `pop_back()`) para robar cartas y extraer jefes, combinándolo con inserciones al inicio (`insert(taberna.begin(), ...)`) para devolver cartas curadas por Corazones al fondo de la taberna.
4. **Uso de Conjuntos (`std::set`) para Deduplicación:** Al evaluar qué poderes de palo se activan en un combo o pareja con As, almacenamos los palos jugados en un `std::set<string>` para garantizar que cada poder se active como máximo una vez por turno, incluso si se juegan varias cartas del mismo palo.

---

## 4. Desafíos Encontrados

* **Orden de resolución de efectos en un mismo turno:** Uno de los puntos más delicados fue respetar la secuencia oficial cuando se combinan varios palos: los efectos de **Corazones** (barajar el descarte y devolverlo al fondo de la taberna) y **Diamantes** (robar cartas) deben ejecutarse antes de calcular el daño final con **Tréboles**, ya que devolver cartas con Corazones permite robar inmediatamente con Diamantes si la taberna estaba vacía.
* **Control de índices duplicados en jugadas múltiples:** Al permitir que el jugador seleccione varias cartas de su mano para formar un combo o acompañar un As, tuvimos que validar que no introdujera dos veces el mismo índice de carta ni índices fuera de rango antes de eliminar elementos de `manojugador`.
* **Estabilidad de la entrada por consola:** En pruebas iniciales, ingresar una letra en lugar de un número provocaba que `std::cin` entrara en estado de fallo y repitiera el menú indefinidamente. Encapsular toda lectura numérica en `leerOpcion()` resolvió el problema en todas las fases del juego.

---

## 5. Limitaciones y Aspectos Pendientes

Aunque el juego cumple con todas las reglas del modo solitario y es completamente jugable de principio a fin, reconocemos las siguientes limitaciones:

1. **Solo implementa el modo de 1 jugador:** El programa soporta únicamente la variante solitaria (límite de mano de 8 cartas y 2 comodines). No incluye el modo cooperativo de 2 a 4 jugadores, donde el tamaño máximo de mano cambia (7, 6 o 5 cartas) y los turnos rotan entre participantes.
2. **Código concentrado en un único archivo:** Toda la implementación se encuentra en `src/regicide.cpp`. Para escalar el proyecto (por ejemplo, añadiendo modo multijugador o guardado de estadísticas), convendría dividirlo en archivos de cabecera (`.hpp`) y módulos separados (`.cpp`).
3. **Dependencia de soporte UTF-8 y ANSI en terminal:** Los símbolos de los palos (`♠`, `♥`, `♦`, `♣`) y los colores requieren una terminal moderna con codificación UTF-8; en consolas básicas sin este soporte los bordes o símbolos pueden verse alterados.
4. **Generador aleatorio clásico:** La mezcla de mazos emplea `std::rand()` con semilla `std::time(nullptr)` en lugar de los generadores modernos de `<random>` (`std::mt19937` y `std::shuffle`), que ofrecen mejor distribución estadística.

---

## 6. Bibliografía y Referencias

* **Badger from Mars.** (2020). *Regicide — Reglamento Oficial (Modo Solitario y Cooperativo)*. Disponible en: [https://www.badgerfrommars.com/regicide](https://www.badgerfrommars.com/regicide) (Consultado para la jerarquía del castillo, valores de cartas, poderes por palo e inmunidades).
* **cppreference.com.** *C++ Standard Library Reference (`<vector>`, `<set>`, `<algorithm>`, `<iostream>`)*. Disponible en: [https://en.cppreference.com/w/cpp](https://en.cppreference.com/w/cpp) (Referencia técnica utilizada para el manejo de contenedores dinámicos, ordenamiento y flujos de entrada/salida).
* **LearnCpp.com.** *C++ Tutorials — Input validation with `std::cin` and ANSI terminal formatting*. Disponible en: [https://www.learncpp.com](https://www.learncpp.com) (Consultado para el manejo de errores de entrada en consola con `cin.clear()` y `cin.ignore()`).
* **Deitel, P., & Deitel, H.** (2014). *Cómo programar en C++* (9.ª ed.). Pearson Educación. (Referencia de estudio para estructuras de datos, paso de parámetros por referencia constante y diseño modular en C++).
* **Joyanes Aguilar, L.** (2008). *Fundamentos de programación: Algoritmos, estructura de datos y objetos* (4.ª ed.). McGraw-Hill. (Consultado para el diseño de máquinas de estados y validación de entradas).
* **Material de la cátedra CI-2125 (Computación I).** Universidad Simón Bolívar. Guías de laboratorio sobre compilación con `g++`, automatización mediante scripts en Bash y control de versiones con Git.
