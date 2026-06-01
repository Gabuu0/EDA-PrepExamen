// Gabriel Garcia Bazan
// EDA-GDV27


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include "Set.h"


// O(n*k) siendo n el tamaño del vector y k la cantidad de minimos pedidos
Set<int> resolver(vector<int> datos,int kMins) {
    Set<int> sol;

    for (int i = 0; i < datos.size(); i++) {
        if (sol.size() < kMins) {
            sol.add(datos[i]);
        }
        else {
            if (datos[i] < sol.getMax()&& !sol.contains(datos[i])) {
                sol.removeMax();
                sol.add(datos[i]);
            }
        }
    }

    return sol;
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int kMins;
    std::cin >> kMins;

    if (kMins ==0)
        return false;
    vector<int> elems;
    int e;
    cin >> e;
    do {
        elems.push_back(e);
        cin >> e;
    } while (e != -1);

    Set<int> sol = resolver(elems,kMins);

    // escribir sol
    cout << sol << endl;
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
