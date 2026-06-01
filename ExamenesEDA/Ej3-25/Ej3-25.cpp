/*
Nombre completo:
DNI:
Usuario del juez:
Puesto de laboratorio:
Qué has conseguido hacer y qué no:
*/

#include <iostream>
#include <stdexcept>
#include <fstream>
#include <list>
#include <set>
#include <utility>
#include <unordered_map>
#include <vector>

using namespace std;

using Jugador = string;
using Equipo = string;

class GestorFutbolistas {
private:
    unordered_map<Equipo, list<Jugador>> equipos;
    unordered_map<Jugador, list<Jugador>::iterator> antiguedadJugadorEnEQuipo;
    unordered_map<Jugador, pair<Equipo, int>> jugadores;
    unordered_map<Jugador, set<Equipo>> historialJugadores;

public:
    // Coste: 
    void fichar(const Jugador& jugador, const Equipo& equipo) {
        if (jugadores.find(jugador) != jugadores.end()) {
            if (jugadores[jugador].first == equipo) return;
            equipos[jugadores[jugador].first].erase(antiguedadJugadorEnEQuipo[jugador]);
        }

        jugadores[jugador].first = equipo;
        equipos[equipo].push_back(jugador);
        antiguedadJugadorEnEQuipo[jugador] = --equipos[equipo].end();
        if (historialJugadores[jugador].find(equipo) == historialJugadores[jugador].end()) {
            historialJugadores[jugador].insert(equipo);
            jugadores[jugador].second++;
        }
    }

    // Coste:
    Equipo equipoActual(const Jugador& jugador) const {
        if (jugadores.find(jugador) == jugadores.end()) {
            throw domain_error("Jugador inexistente");
        }
        else return jugadores.at(jugador).first;
    }

    // Coste:O(1) en promedio, en peor caso lineal en la cantidad de equipos que tenga el map
    int fichados(const Equipo& equipo) const {
        if (equipos.find(equipo) == equipos.end()) {
            throw domain_error("Equipo inexistente");
        }
        else return equipos.at(equipo).size();
    }

    // Coste: 
    list<Jugador> ultimosFichajes(const Equipo& equipo, int n) const {
        if (equipos.find(equipo) == equipos.end()) {
            throw domain_error("Equipo inexistente");
        }
        else {
            list<Jugador> ultimos;
            list<Jugador>::const_reverse_iterator it = equipos.at(equipo).rbegin();
            for (int j = 0; j < n && it != equipos.at(equipo).rend(); j++, ++it) {
                ultimos.push_back(*it);
            }
            return ultimos;
        }
    }

    // Coste:
    int cuantosEquipos(const Jugador& jugador) const {
        if (jugadores.find(jugador) == jugadores.end()) return 0;
        else return jugadores.at(jugador).second;
    }
};


bool resuelveCaso() {
    string operacion;
    cin >> operacion;
    if (!cin) return false;

    GestorFutbolistas gestor;
    while (operacion != "FIN") {
        try {
            if (operacion == "fichar") {
                string jugador, equipo;
                cin >> jugador >> equipo;
                gestor.fichar(jugador, equipo);
            }
            else if (operacion == "equipo_actual") {
                string jugador;
                cin >> jugador;
                string equipo = gestor.equipoActual(jugador);
                cout << "El equipo de " << jugador << " es " << equipo << endl;
            }
            else if (operacion == "fichados") {
                string equipo;
                cin >> equipo;
                int n = gestor.fichados(equipo);
                cout << "Jugadores fichados por " << equipo << ": " << n << endl;
            }
            else if (operacion == "ultimos_fichajes") {
                string equipo;
                int n;
                cin >> equipo >> n;
                list<string> ultimos = gestor.ultimosFichajes(equipo, n);
                cout << "Ultimos fichajes de " << equipo << ": ";
                for (const auto& jugador : ultimos) {
                    cout << jugador << " ";
                }
                cout << endl;
            }
            else if (operacion == "cuantos_equipos") {
                string jugador;
                cin >> jugador;
                int n = gestor.cuantosEquipos(jugador);
                cout << "Equipos que han fichado a " << jugador << ": " << n << endl;
            }
        }
        catch (std::exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }
        cin >> operacion;
    }

    cout << "---\n";
    return true;
}

//#define DOMJUDGE
int main() {
#ifndef DOMJUDGE
    ifstream in("input3.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif

    while (resuelveCaso()) {}

#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
#endif
    return 0;
}
