// Gabriel Garcia Bazan
// EDA-GDV27


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>


// función que resuelve el problema
bool resolver(std::vector<int> datos, int pos) {
    int n = datos.size();
    if (pos == n - 1) {
        return true;
    }

    int min, max;
    max = datos[0];
    min = datos[pos+1];
    

    for (int i = 0; i <= pos; i++) {
        if (datos[i] > max) {
            max = datos[i];
        }
    }
    for (int j = pos + 1; j < n; j++) {
        if (datos[j] < min) {
            min = datos[j];
        }
    }

    return max < min;
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int numDatos, pos;
    std::cin >> numDatos;
    std::cin >> pos;
    std::vector <int> datos(numDatos);
    for (int &e : datos) {
        std::cin >> e;
    }

    bool sol = resolver(datos,pos);
    // escribir sol
    if (sol) {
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