// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include "Set.h"


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int numDatosSet1, numDatosSet2;
    int aux;
    Set<int> set1,set2;
    std::cin >> numDatosSet1;
    for (int i = 0; i < numDatosSet1; i++) {
        std::cin >> aux;
        set1.add(aux);
    }
    std::cin >> numDatosSet2;
    for (int i = 0; i < numDatosSet2; i++) {
        std::cin >> aux;
        set2.add(aux);
    }
    if (!std::cin)
        return false;

    // escribir sol
    if (set1 <= set2) {
        std::cout << 1;
    }
    else {
        std::cout << 0;
    }
    std::cout << std::endl;

    return true;

}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("datos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif 


    while (resuelveCaso())
        ;


    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}