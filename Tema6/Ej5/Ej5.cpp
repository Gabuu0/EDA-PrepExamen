// Nombre del alumno .....
// EDA-GDV27


#include <iostream>
#include <iomanip>
#include <fstream>
#include <climits>
#include <algorithm>
#include "bintree_eda.h"


struct sol {
    bool SearchBinTree;
    int min;
    int max;
};


sol isSearchBinTree(bintree<int> const& arb) {
    if (arb.empty()) {
        return sol{ true, INT_MAX, INT_MIN };
    }

    auto izqrd = isSearchBinTree(arb.left());
    auto derecha = isSearchBinTree(arb.right());

    bool searchBT = izqrd.SearchBinTree && derecha.SearchBinTree &&
                    izqrd.max < arb.root() && derecha.min > arb.root();

    int min = std::min(arb.root(),izqrd.min );
    int max = std::max(arb.root(),derecha.max);

    return sol{ searchBT,min, max };

}

// función que resuelve el problema
bool resuelveCaso(bintree<int> datos) {
    return isSearchBinTree(datos).SearchBinTree;
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    bintree<int> arbol = leerArbol(-1);
    
    // escribir sol
    if (resuelveCaso(arbol)) {
        std::cout << "SI";
    }
    else {
        std::cout << "NO";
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