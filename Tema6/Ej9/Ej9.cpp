// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include "bintree_eda.h"

// función que resuelve el problema
std::pair<bool,int> encuentraExcursionistas(bintree<int> a, int& equipos) {
    if (a.empty()) {
        return { false,0 };
    }
    if (a.left().empty() && a.right().empty()) {
        if (a.root() != 0) equipos++;
        return (a.root() != 0) ? std::pair<bool,int>{true, a.root()} : std::pair<bool, int>{false, 0};
    }
    std::pair<bool, int> left = encuentraExcursionistas(a.left(), equipos);
    std::pair<bool, int> right = encuentraExcursionistas(a.right(), equipos);
    int excursionistas =0;
    bool encontrados = false;
    if (left.first && right.first) {
        excursionistas = std::max(left.second, right.second);
    }
    else if (left.first) {
        excursionistas = left.second;
    }
    else if (right.first) {
        excursionistas = right.second;
    }
    
    if (a.root() != 0) {
        if ((!left.first && !right.first)) equipos++;
        excursionistas+=a.root();
    }
    encontrados = left.first || right.first ||a.root() != 0;
    return { encontrados, excursionistas };
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    bintree<int> arb;
    arb = leerArbol(-1); // -1 es la repr. de arbol vacio
    int excursionistas = 0, equipos = 0;
    excursionistas = encuentraExcursionistas(arb, equipos).second;

    std::cout << equipos << " " << excursionistas;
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