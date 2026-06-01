// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include "bintree_eda.h"
#include <algorithm>

// función que resuelve el problema
std::pair<int,int> calculaDiametro(bintree<char> a) {
    if (a.empty()) return {0, 0};
    if (a.left().empty() && a.right().empty()) return { 1,1 };

    std::pair<int,int> l = calculaDiametro(a.left());
    std::pair<int, int> r = calculaDiametro(a.right());
    int alt = std::max(l.first, r.first)+1;
    int diametroAct = l.first + r.first + 1;

    int diametroMax = std::max(std::max(l.second,r.second),diametroAct);
    return { alt,diametroMax };

}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    bintree<char> arb;
    arb = leerArbol('.'); // -1 es la repr. de arbol vacio

    int diametro = calculaDiametro(arb).second;
    std::cout << diametro << std::endl;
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