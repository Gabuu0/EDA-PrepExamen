// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include "bintree_eda.h"

// función que resuelve el problema
bool resolver(const bintree<char>& l, const bintree<char>& r) {
    if (l.empty() && r.empty()) return true;
    if (l.empty() || r.empty()) return false;


    bool izq = resolver(l.left(), r.right());
    bool der = resolver(l.right(), r.left());

    return izq && der;
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    bintree<char> arb;
    arb = leerArbol('.');

    bool sol = resolver(arb.left(),arb.right());
    // escribir sol
    if (sol) {
        std::cout << "SI";
    }
    else std::cout << "NO";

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