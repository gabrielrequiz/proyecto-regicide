#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <set>

using namespace std;

// Codigos de color ANSI para terminal
const string RESET   = "\033[0m";
const string BOLD    = "\033[1m";
const string ROJO    = "\033[31m";
const string VERDE   = "\033[32m";
const string AMARILLO= "\033[33m";
const string CIAN    = "\033[36m";
const string GRIS    = "\033[90m";

struct Carta {
    string palo;
    string nombre;
    int valor;
};

struct Enemigo {
    Carta carta;
    int vida;
    int vidaMax;
    int ataque;
};

int leerOpcion() {
    int opcion;
    while (!(cin >> opcion)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << ROJO << "Entrada invalida. Ingresa un numero: " << RESET;
    }
    return opcion;
}

string simboloPalo(const string& palo) {
    if (palo == "Corazones") return "\u2665"; // ♥
    if (palo == "Diamantes") return "\u2666"; // ♦
    if (palo == "Treboles")  return "\u2663"; // ♣
    return "\u2660";                          // ♠
}

string colorPalo(const string& palo) {
    if (palo == "Corazones" || palo == "Diamantes") return ROJO + BOLD;
    return CIAN + BOLD;
}

// Dibuja la carta del enemigo activo y su barra de estado
void mostrarEnemigoASCII(const Enemigo& enemigo, int escudo, int restantes, int taberna, int descarte, int comodines) {
    int ataqueEfectivo = max(0, enemigo.ataque - escudo);
    string col = colorPalo(enemigo.carta.palo);
    string sim = simboloPalo(enemigo.carta.palo);
    string nom = enemigo.carta.nombre;
    string nomPad = (nom.size() == 1) ? (nom + " ") : nom;

    cout << "\n" << AMARILLO << "=======================================" << RESET << endl;
    cout << BOLD << " CASTILLO: " << restantes << "/12" << RESET
         << " | Taberna: " << taberna << " | Desc: " << descarte
         << " | Comodines: " << VERDE << comodines << RESET << endl;
    cout << AMARILLO << "=======================================" << RESET << endl;

    cout << col << "   ┌─────────┐" << RESET << "   " << BOLD << enemigo.carta.nombre << " de " << enemigo.carta.palo << RESET << endl;
    cout << col << "   │ " << nomPad << "    " << sim << " │" << RESET << "   " << ROJO << "VIDA:   " << max(0, enemigo.vida) << " / " << enemigo.vidaMax << RESET << endl;
    cout << col << "   │    " << sim << "    │" << RESET << "   " << AMARILLO << "ATAQUE: " << ataqueEfectivo << RESET << GRIS << " (Base " << enemigo.ataque << " - Esc " << escudo << ")" << RESET << endl;
    cout << col << "   │ " << sim << "    " << nomPad << " │" << RESET << endl;
    cout << col << "   └─────────┘" << RESET << endl;
}

// Dibuja la mano del jugador en cuadricula ASCII (4 cartas por fila para caber en pantalla de celular)
void mostrarManoASCII(const vector<Carta>& mano) {
    cout << "\n" << BOLD << "--- TU MANO (" << mano.size() << " cartas) ---" << RESET << endl;
    if (mano.empty()) {
        cout << GRIS << "(Sin cartas en la mano)" << RESET << endl;
        return;
    }

    const int POR_FILA = 4;
    for (int inicio = 0; inicio < (int)mano.size(); inicio += POR_FILA) {
        int fin = min(inicio + POR_FILA, (int)mano.size());

        // Borde superior
        for (int i = inicio; i < fin; i++) {
            cout << colorPalo(mano[i].palo) << "┌───────┐ " << RESET;
        }
        cout << endl;

        // Fila 2: Valor arriba izquierda + simbolo arriba derecha
        for (int i = inicio; i < fin; i++) {
            string nom = (mano[i].nombre == "As") ? "A" : mano[i].nombre;
            string nomPad = (nom.size() == 1) ? (nom + " ") : nom;
            cout << colorPalo(mano[i].palo) << "│" << nomPad << "    " << simboloPalo(mano[i].palo) << "│ " << RESET;
        }
        cout << endl;

        // Fila 3: Simbolo central
        for (int i = inicio; i < fin; i++) {
            cout << colorPalo(mano[i].palo) << "│   " << simboloPalo(mano[i].palo) << "   │ " << RESET;
        }
        cout << endl;

        // Fila 4: Numero de opcion [1]..[8]
        for (int i = inicio; i < fin; i++) {
            cout << colorPalo(mano[i].palo) << "│  " << RESET << BOLD << "[" << (i + 1) << "]" << RESET
                 << colorPalo(mano[i].palo) << "  │ " << RESET;
        }
        cout << endl;

        // Borde inferior
        for (int i = inicio; i < fin; i++) {
            cout << colorPalo(mano[i].palo) << "└───────┘ " << RESET;
        }
        cout << endl;
    }
}

vector<Carta> crearbaraja() {
    vector<Carta> baraja;
    string palos[4] = {"Corazones", "Diamantes", "Treboles", "Espadas"};
    string nombres[13] = {"As", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    int valores[13] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 15, 20};

    for (int p = 0; p < 4; p++) {
        for (int n = 0; n < 13; n++) {
            Carta c;
            c.palo = palos[p];
            c.nombre = nombres[n];
            c.valor = valores[n];
            baraja.push_back(c);
        }
    }
    return baraja;
}

vector<Carta> barajar(vector<Carta> baraja) {
    for (int i = baraja.size() - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Carta temp = baraja[i];
        baraja[i] = baraja[j];
        baraja[j] = temp;
    }
    return baraja;
}

void prepararCastillo(vector<Carta>& barajaOriginal, vector<Carta>& castilloJacks, vector<Carta>& castilloReinas, vector<Carta>& castilloReyes) {
    for (int i = 0; i < (int)barajaOriginal.size(); i++) {
        if (barajaOriginal[i].nombre == "J") {
            castilloJacks.push_back(barajaOriginal[i]);
        } else if (barajaOriginal[i].nombre == "Q") {
            castilloReinas.push_back(barajaOriginal[i]);
        } else if (barajaOriginal[i].nombre == "K") {
            castilloReyes.push_back(barajaOriginal[i]);
        }
    }
}

vector<Carta> preparartaberna(vector<Carta>& barajaOriginal) {
    vector<Carta> taberna;
    for (int i = 0; i < (int)barajaOriginal.size(); i++) {
        if (barajaOriginal[i].nombre != "J" &&
            barajaOriginal[i].nombre != "Q" &&
            barajaOriginal[i].nombre != "K") {
            taberna.push_back(barajaOriginal[i]);
        }
    }
    return taberna;
}

void robarCartas(vector<Carta>& taberna, vector<Carta>& manojugador, int cantidad, int limiteMano) {
    for (int i = 0; i < cantidad; i++) {
        if (!taberna.empty() && (int)manojugador.size() < limiteMano) {
            manojugador.push_back(taberna.back());
            taberna.pop_back();
        }
    }
}

bool sacarSiguienteEnemigo(vector<Carta>& jacks, vector<Carta>& reinas, vector<Carta>& reyes, Enemigo& actual) {
    if (!jacks.empty()) {
        actual.carta = jacks.back();
        jacks.pop_back();
        actual.vida = 20;
        actual.vidaMax = 20;
        actual.ataque = 10;
        return true;
    } else if (!reinas.empty()) {
        actual.carta = reinas.back();
        reinas.pop_back();
        actual.vida = 30;
        actual.vidaMax = 30;
        actual.ataque = 15;
        return true;
    } else if (!reyes.empty()) {
        actual.carta = reyes.back();
        reyes.pop_back();
        actual.vida = 40;
        actual.vidaMax = 40;
        actual.ataque = 20;
        return true;
    }
    return false;
}

bool validarJugada(const vector<Carta>& jugadas) {
    if (jugadas.empty()) return false;
    if (jugadas.size() == 1) return true;

    // Regla de Companero Animal: un As puede acompanar a una sola carta adicional
    if (jugadas.size() == 2 && (jugadas[0].nombre == "As" || jugadas[1].nombre == "As")) {
        return true;
    }

    // Regla de Combo: 2 a 4 cartas del mismo numero cuya suma no supere 10
    string nombreBase = jugadas[0].nombre;
    int suma = 0;
    for (const auto& c : jugadas) {
        if (c.nombre != nombreBase || c.nombre == "As") {
            return false;
        }
        suma += c.valor;
    }
    return suma <= 10;
}

int main() {
    srand(time(0));

    vector<Carta> miMazo = crearbaraja();
    miMazo = barajar(miMazo);

    vector<Carta> jacks, reinas, reyes;
    prepararCastillo(miMazo, jacks, reinas, reyes);

    vector<Carta> taberna = preparartaberna(miMazo);
    vector<Carta> descarte;
    vector<Carta> manojugador;

    const int LIMITE_MANO = 8;
    int comodines = 2;
    robarCartas(taberna, manojugador, LIMITE_MANO, LIMITE_MANO);

    Enemigo enemigoActual;
    sacarSiguienteEnemigo(jacks, reinas, reyes, enemigoActual);
    int escudoEspadas = 0;
    bool salirJuego = false;

    while (!salirJuego) {
        int enemigosRestantes = jacks.size() + reinas.size() + reyes.size() + 1;

        mostrarEnemigoASCII(enemigoActual, escudoEspadas, enemigosRestantes, taberna.size(), descarte.size(), comodines);

        if (manojugador.empty() && comodines == 0) {
            cout << ROJO << BOLD << "\nTe quedaste sin cartas ni comodines. DERROTA." << RESET << endl;
            break;
        }

        mostrarManoASCII(manojugador);

        cout << GRIS << "Opciones extra: ";
        if (comodines > 0) cout << "[0] Usar Comodin  ";
        cout << "[-1] Salir de la partida" << RESET << endl;

        cout << "\nCuantas cartas vas a jugar? (1-" << min(4, (int)manojugador.size()) << "): ";
        int cantidadAJugar = leerOpcion();

        if (cantidadAJugar == -1) {
            cout << AMARILLO << "Partida abandonada. Saliendo del juego..." << RESET << endl;
            break;
        }

        if (cantidadAJugar == 0) {
            if (comodines <= 0) {
                cout << ROJO << "Ya no te quedan comodines disponibles." << RESET << endl;
                continue;
            }
            comodines--;
            for (const auto& c : manojugador) {
                descarte.push_back(c);
            }
            manojugador.clear();
            robarCartas(taberna, manojugador, LIMITE_MANO, LIMITE_MANO);
            cout << VERDE << "-> Comodin usado! Mano renovada a " << manojugador.size()
                 << " cartas y evitas el ataque este turno." << RESET << endl;
            continue;
        }

        if (cantidadAJugar < 1 || cantidadAJugar > (int)manojugador.size() || cantidadAJugar > 4) {
            cout << ROJO << "Cantidad invalida. Intenta de nuevo." << RESET << endl;
            continue;
        }

        vector<int> indicesElegidos;
        vector<Carta> cartasJugadas;
        bool seleccionValida = true;

        for (int i = 0; i < cantidadAJugar; i++) {
            cout << "Numero de carta #" << i + 1 << " (1-" << manojugador.size() << ", -1 salir): ";
            int idx = leerOpcion();

            if (idx == -1) {
                cout << AMARILLO << "Partida abandonada. Saliendo del juego..." << RESET << endl;
                salirJuego = true;
                break;
            }
            if (idx < 1 || idx > (int)manojugador.size()) {
                cout << ROJO << "Indice fuera de rango." << RESET << endl;
                seleccionValida = false;
                break;
            }
            if (find(indicesElegidos.begin(), indicesElegidos.end(), idx - 1) != indicesElegidos.end()) {
                cout << ROJO << "No puedes elegir la misma carta dos veces." << RESET << endl;
                seleccionValida = false;
                break;
            }
            indicesElegidos.push_back(idx - 1);
            cartasJugadas.push_back(manojugador[idx - 1]);
        }

        if (salirJuego) break;
        if (!seleccionValida) continue;

        if (!validarJugada(cartasJugadas)) {
            cout << ROJO << "Jugada invalida! Solo puedes jugar: 1 carta, un As + 1 carta, "
                 << "o cartas del mismo numero cuya suma sea <= 10." << RESET << endl;
            continue;
        }

        sort(indicesElegidos.rbegin(), indicesElegidos.rend());
        for (int idx : indicesElegidos) {
            descarte.push_back(manojugador[idx]);
            manojugador.erase(manojugador.begin() + idx);
        }

        int valorTotal = 0;
        set<string> palosActivos;
        cout << "\n" << BOLD << "Jugaste: " << RESET;
        for (int i = 0; i < (int)cartasJugadas.size(); i++) {
            cout << colorPalo(cartasJugadas[i].palo) << cartasJugadas[i].nombre << simboloPalo(cartasJugadas[i].palo) << RESET
                 << (i + 1 < (int)cartasJugadas.size() ? " + " : "");
            valorTotal += cartasJugadas[i].valor;
            palosActivos.insert(cartasJugadas[i].palo);
        }
        cout << " (Valor total: " << valorTotal << ")" << endl;

        int dano = valorTotal;

        // Activar poderes de los palos
        for (const string& palo : palosActivos) {
            if (palo == enemigoActual.carta.palo) {
                cout << GRIS << "-> El enemigo es inmune a " << palo << " " << simboloPalo(palo) << RESET << endl;
            } else {
                if (palo == "Corazones") {
                    descarte = barajar(descarte);
                    int recicladas = 0;
                    for (int i = 0; i < valorTotal && !descarte.empty(); i++) {
                        taberna.insert(taberna.begin(), descarte.back());
                        descarte.pop_back();
                        recicladas++;
                    }
                    cout << ROJO << "-> Corazones " << simboloPalo(palo) << ": Reciclaste " << recicladas << " cartas a la taberna." << RESET << endl;
                } else if (palo == "Diamantes") {
                    int antes = manojugador.size();
                    robarCartas(taberna, manojugador, valorTotal, LIMITE_MANO);
                    cout << ROJO << "-> Diamantes " << simboloPalo(palo) << ": Robaste " << (manojugador.size() - antes) << " cartas." << RESET << endl;
                } else if (palo == "Treboles") {
                    dano *= 2;
                    cout << CIAN << "-> Treboles " << simboloPalo(palo) << ": Dano duplicado a " << dano << "!" << RESET << endl;
                } else if (palo == "Espadas") {
                    escudoEspadas += valorTotal;
                    cout << CIAN << "-> Espadas " << simboloPalo(palo) << ": Escudo aumentado a " << escudoEspadas << "." << RESET << endl;
                }
            }
        }

        // Infligir dano
        enemigoActual.vida -= dano;
        cout << BOLD << "Infliges " << dano << " de dano al enemigo." << RESET << endl;

        if (enemigoActual.vida <= 0) {
            if (enemigoActual.vida == 0) {
                cout << VERDE << BOLD << "IMPACTO EXACTO! El enemigo va al tope de la taberna." << RESET << endl;
                taberna.push_back(enemigoActual.carta);
            } else {
                cout << VERDE << "Enemigo derrotado! Va al descarte." << RESET << endl;
                descarte.push_back(enemigoActual.carta);
            }

            escudoEspadas = 0;
            if (!sacarSiguienteEnemigo(jacks, reinas, reyes, enemigoActual)) {
                cout << VERDE << BOLD << "\nFELICIDADES! Derrotaste a todo el castillo. VICTORIA!" << RESET << endl;
                break;
            }
            continue;
        }

        // Defensa contra ataque enemigo
        int danoRecibido = max(0, enemigoActual.ataque - escudoEspadas);
        if (danoRecibido == 0) {
            cout << CIAN << "Bloqueaste todo el ataque con tus Espadas." << RESET << endl;
        } else {
            cout << ROJO << "\nEl enemigo ataca por " << danoRecibido << " de dano. Descarta cartas que sumen >= " << danoRecibido << "." << RESET << endl;
            int defensaAcumulada = 0;

            while (defensaAcumulada < danoRecibido) {
                if (manojugador.empty()) {
                    cout << ROJO << BOLD << "No tienes mas cartas para cubrir el dano. DERROTA!" << RESET << endl;
                    return 0;
                }
                mostrarManoASCII(manojugador);
                cout << "Falta cubrir: " << AMARILLO << (danoRecibido - defensaAcumulada) << RESET << ". Carta a descartar (-1 salir): ";
                int idxDef = leerOpcion();

                if (idxDef == -1) {
                    cout << AMARILLO << "Partida abandonada. Saliendo del juego..." << RESET << endl;
                    salirJuego = true;
                    break;
                }
                if (idxDef < 1 || idxDef > (int)manojugador.size()) {
                    cout << ROJO << "Indice invalido." << RESET << endl;
                    continue;
                }

                Carta descartada = manojugador[idxDef - 1];
                defensaAcumulada += descartada.valor;
                descarte.push_back(descartada);
                manojugador.erase(manojugador.begin() + (idxDef - 1));
            }
            if (!salirJuego) {
                cout << VERDE << "Ataque cubierto." << RESET << endl;
            }
        }
    }

    return 0;
}
