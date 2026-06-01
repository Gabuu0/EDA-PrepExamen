// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>


// función que resuelve el problema
int resolver(std::vector<int>& sec, int ini, int fin) {
    int n = fin - ini;
    if (n == 1) return sec[ini];
    if (n == 2) if (sec[ini] < sec[ini + 1]) return sec[ini]; else return sec[ini + 1];

    int mitad = (ini + fin) / 2;
    if (sec[mitad]< sec[mitad - 1] && sec[mitad] < sec[mitad + 1]) return sec[mitad];

    if (sec[mitad] > sec[mitad-1]) return resolver(sec, ini, mitad);
    else  return resolver(sec, mitad, fin);
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int tam;
    std::cin >> tam;
    if (!std::cin)
        return false;

    std::vector<int> data;
    for (int i = 0; i < tam; i++) {
        int x;
        std::cin >> x;
        data.push_back(x);
    }


    int sol = resolver(data, 0 , data.size());

    // escribir sol
    std::cout << sol << std::endl;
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