
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <utility>
#include <vector>
using namespace std;


struct dataTeam {
    unordered_map<string, pair<int,bool>> problems;
    int nResueltos;
    int tiempoTotal;

    dataTeam(string problemName, pair<int, bool> problemData,  int r, int t) {
        nResueltos = r;
        tiempoTotal = t;
        problems[problemName] = problemData;
    }
    dataTeam() {
        nResueltos = 0;
        tiempoTotal = 0;
    }
};

//Tiene una complejidad O(1) en promedio por ser un unordered map ya que solo busca si el equipo/problema ya está en el map
//pero debido luego se pasa la info de este unordered map a un vector y se hace un sort la complejidad se vuelve n*log n
//con n siendo el numero de equipos que haya en el map
void procesaEnvios(unordered_map<string, dataTeam>& resultados) {
    string equipo, problema, veredicto;
    int minuto;

    cin >> equipo;
    while (equipo != "FIN") {
        cin >> problema >> minuto >> veredicto;
        if (resultados.find(equipo) != resultados.end()) {
            dataTeam& d = resultados[equipo];
            if (veredicto == "AC") {
                if (d.problems.find(problema) == d.problems.end()) {
                    d.problems[problema] = { 1,true };
                    d.nResueltos++;
                    d.tiempoTotal += minuto;
                }
                else if (!d.problems[problema].second) {
                    d.problems[problema].first++;
                    d.problems[problema].second = true;
                    d.nResueltos++;
                    d.tiempoTotal += minuto + ((d.problems[problema].first - 1) * 20);
                }
            }
            else {
                if (d.problems.find(problema) == d.problems.end()) {
                    d.problems[problema] = { 1,false };
                }
                else if (!d.problems[problema].second) {
                    d.problems[problema].first++;
                }
            }
        }
        else {
            if (veredicto == "AC") {
                resultados[equipo] = dataTeam(problema, { 1,true }, 1, minuto);
            }
            else {
                resultados[equipo] = dataTeam(problema, { 1,false }, 0, 0);
            }
        }

        cin >> equipo;
    }

}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    unordered_map<string,dataTeam> resultados;
    procesaEnvios(resultados);
    vector<pair<string, dataTeam>> ordenado(resultados.begin(), resultados.end());

    sort(ordenado.begin(), ordenado.end(),
        [](pair<string, dataTeam>& a, pair<string, dataTeam>& b) {
            if (a.second.nResueltos != b.second.nResueltos)
                return a.second.nResueltos > b.second.nResueltos; 
            if (a.second.tiempoTotal != b.second.tiempoTotal)
                return a.second.tiempoTotal < b.second.tiempoTotal; 
            return a.first < b.first; 
        });


    for (pair<string, dataTeam>& e : ordenado) {
        cout << e.first << " " << e.second.nResueltos << " " << e.second.tiempoTotal << endl;
     }
     // Se imprime la salida
     cout << "---\n";
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("input.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif

    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();

    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    //system("PAUSE");
#endif

    return 0;
}