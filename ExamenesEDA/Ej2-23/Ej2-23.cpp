// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <climits>
#include "bintree_eda.h"
#include <utility>
#include <algorithm>

using Dragones = int;
using Hoja = int;
std::pair<Dragones,Hoja> menosDragones(const bintree<int>& a) {
    if (a.empty()) return { INT_MAX, -1};
    if (a.left().empty() && a.right().empty()) return {0,a.root()};

    std::pair<Dragones, Hoja> l = menosDragones(a.left());
    std::pair<Dragones,Hoja> r =menosDragones(a.right());

    Dragones minDragones = std::min(l.first,r.first);
    Hoja hojaSolu = (minDragones == l.first) ? l.second : r.second;
    if (a.root() == 1) {
        minDragones++;
    }
    return { minDragones,hojaSolu };
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    bintree<int> arb;
    arb = leerArbol(-1);
    if (arb.root() == 0) {
        int sol = menosDragones(arb).second;
        // escribir sol
        std::cout << sol;
    }
    std::cout << std::endl;
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("datos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif 


    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();


    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}