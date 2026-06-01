// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include "bintree_eda.h"
#include <algorithm>

int calcularCaudal(bintree<int> a, int& navegables) {
    if (a.empty()) {
        return 0;
    }
    //si es una hoja
    if (a.left().empty() && a.right().empty()) {
        return 1;
    }
    else {
        int caudal = calcularCaudal(a.left(),navegables) + calcularCaudal(a.right(),navegables) - a.root();
        if (caudal >= 3) navegables++;
        caudal = std::max(0, caudal);
        return caudal;
    }
}
// función que resuelve el problema
int tramosNavegables(bintree<int> arbol) {
    int navegables = 0;
    if (!arbol.empty()) {
        int l = calcularCaudal(arbol.left(), navegables);
        int r = calcularCaudal(arbol.right(), navegables);
    }
    return navegables;
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    bintree<int> arb;
    arb = leerArbol(-1); // -1 es la repr. de arbol vacio
    int navegables = 0;
    int sol = tramosNavegables(arb);
    std::cout << sol << std::endl;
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