/*
Nombre completo: Gabriel Garcia Bazan
DNI:
Usuario del juez:EDA-GDV27
Puesto de laboratorio:
Qué has conseguido hacer y qué no:
*/

#include <iostream>
#include <stdexcept>
#include <fstream>
#include <vector>
#include <cassert>
#include <utility>
#include <list>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <set>

using namespace std;


using paciente = string;
using gravedad = int;

class urgencias {
protected:
    unordered_map<gravedad, list<paciente>> pacientes;
    unordered_map<paciente, pair<gravedad,list<paciente>::iterator>> gravedadPacientes;
    set<paciente> pacientesRecuperados;

public:
    // coste: O(1) en promedio
    void nuevo_paciente(paciente p, gravedad g) {
        if (g < 1 || g > 3) throw domain_error("Gravedad incorrecta");

        if (gravedadPacientes.find(p) != gravedadPacientes.end())
            throw domain_error("Paciente repetido");

        pacientes[g].push_back(p);
        auto it = --pacientes[g].end(); 
        gravedadPacientes[p] = { g, it };
    }

    // coste:O(1) en promedio
    int gravedad_actual(paciente p) const {
        auto it = gravedadPacientes.find(p);
        if (it == gravedadPacientes.end()) throw domain_error("Paciente inexistente");
        return it->second.first;
    }

    // coste: O(1) en promedio
    paciente siguiente() {
        for (int g = 3; g >= 1; g--) {
            if (!pacientes[g].empty()) {
                paciente p = pacientes[g].front();
                pacientes[g].pop_front();
                gravedadPacientes.erase(p);
                return p;
            }
        }
        throw domain_error("No hay pacientes");
    }

    // coste: O(n*log(n)) con n siendo el numero de elementos en el set pacientesRecuperados
    void mejora(paciente p) {
        auto it = gravedadPacientes.find(p);
        if (it == gravedadPacientes.end()) throw domain_error("Paciente inexistente");

        int g = it->second.first;
        auto lit = it->second.second;

        pacientes[g].erase(lit);
        --(it->second.first);

        if (it->second.first >= 1) {
            pacientes[it->second.first].push_front(p);
            it->second.second = pacientes[it->second.first].begin();
        }
        else {
            pacientesRecuperados.insert(p);
            gravedadPacientes.erase(it);
        }
    }

    // coste:O(1)
    list<paciente> recuperados() const {
        
        return list<paciente>(pacientesRecuperados.begin(),pacientesRecuperados.end());
    }


};

bool resuelveCaso() { // No tocar esta función
    string orden, pac;
    int grav;
    cin >> orden;
    if (!cin) return false;

    urgencias sala;

    while (orden != "FIN") {
        try {
            if (orden == "nuevo_paciente") {
                cin >> pac >> grav;
                sala.nuevo_paciente(pac, grav);
            }
            else if (orden == "gravedad_actual") {
                cin >> pac;
                int g = sala.gravedad_actual(pac);
                cout << "La gravedad de " << pac << " es " << g << '\n';
            }
            else if (orden == "siguiente") {
                string p = sala.siguiente();
                cout << "Siguiente paciente: " << p << '\n';
            }
            else if (orden == "recuperados") {
                auto lista = sala.recuperados();
                cout << "Lista de recuperados:";
                for (auto& p : lista)
                    cout << ' ' << p;
                cout << '\n';
            }
            else if (orden == "mejora") {
                cin >> pac;
                sala.mejora(pac);
            }
        }
        catch (std::domain_error e) {
            std::cout << "ERROR: " << e.what() << '\n';
        }
        std::cin >> orden;
    }
    std::cout << "---\n";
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
