// Gabriel Garcia Bazan
// EDA-GDV27


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

// función que resuelve el problema
bool resolver(std::vector<int> datos) {
    bool creciente;
    if (datos[0] < datos[1]) {
        creciente = true;
    }
    else if (datos[0] > datos[1]){ creciente = false; }
    else { return false; }
    int i = 0;
    while (i < (datos.size() - 1)) {
        if ((!creciente && (datos[i]< datos[i+1]))||
            (creciente && (datos[i] > datos[i + 1]))||
            datos[i] == datos[i+1]) {
            return false;
        }
        i++;
    }
    return true;
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int numDatos;
    std::cin >> numDatos;
    if (numDatos==0)
        return false;
    std::vector<int> datos(numDatos);
    for (int i = 0; i < numDatos;i++) {
        std::cin >> datos[i];
    }
    bool sol = resolver(datos);

    // escribir sol
    if (sol) {
        std::cout << "DALTON";
    }
    else {
        std::cout << "DESCONOCIDOS";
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
