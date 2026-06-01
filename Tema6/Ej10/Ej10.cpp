// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include "bintree_eda.h"
#include <algorithm>

// función que resuelve el problema
std::pair<std::string,int> regresoEnanos(bintree<std::string> a) {
    if (a.empty()) return { "",0 };
    if (a.left().empty() && a.right().empty()) return { a.root(),1 };

    std::pair<std::string, int> l = regresoEnanos(a.left());
    std::pair<std::string, int> r = regresoEnanos(a.right());
    int numEnanos = l.second + r.second;
    std::string lider = std::min(l.first, r.first);
    if (l.first == ""|| r.second > l.second)lider = r.first;
    else if (r.first == ""|| l.second > r.second)lider = l.first;
    else {
        lider = std::min(l.first, r.first);
    }
    if (a.root() == "Orcos") {
        numEnanos = numEnanos/2;
    }

    if (numEnanos <= 0) return { "",0 };
    else return { lider,numEnanos };
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    bintree<std::string> arb;
    const char* limite = ".";
    std::string limit(limite);
    arb = leerArbol(limit); // -1 es la repr. de arbol vacio
    std::pair<std::string, int> sol = regresoEnanos(arb);
    if (sol.second != 0) {
        std::cout << sol.first << " " << sol.second;
    }
    else {
        std::cout << "Ninguno";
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
    //system("PAUSE");
#endif

    return 0;
}