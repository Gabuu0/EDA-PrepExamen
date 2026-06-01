// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <utility>
#include <vector>
// función que resuelve el problema
std::pair<int,int> resolver(const std::vector<int>& ascendente,const std::vector<int>& descendente, int ini,int fin) {
    int n = fin - ini;
    if (ini == fin) return{ ini - 1,ini };

    int mitad = (ini + fin) / 2;
    if (ascendente[mitad] == descendente[mitad]) return{ mitad,-1 };

    if (ascendente[mitad] > descendente[mitad]) return resolver(ascendente, descendente, ini, mitad);
    else return resolver(ascendente, descendente, mitad + 1, fin);
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int tam;
    std::cin >> tam;
    if (tam == 0) return false;
    std::vector<int> ascendente(tam);
    std::vector<int> descendente(tam);
    for (int i = 0; i < tam; i++) {
        std::cin >> ascendente[i];
    }
    for (int i = 0; i < tam; i++) {
        std::cin >> descendente[i];
    }
    std::pair<int,int> sol = resolver(ascendente,descendente,0,tam);

    // escribir sol
    if (sol.second != -1) {
        std::cout <<"NO " << sol.first << " " << sol.second;
    }
    else {
        std::cout << "SI " << sol.first;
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