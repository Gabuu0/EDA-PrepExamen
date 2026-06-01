// Gabriel Garcia Bazan
// EDA.GDV27


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>


// función que resuelve el problema
std::vector<int> resolver(std::vector<int> datos) {
    std::vector<int> solu(2);
    solu[0] = solu[1] = 0;

    for (int i = 1; i < datos.size() - 1; i++) {
        if (datos[i-1]> datos[i] && datos[i+1]> datos[i]) {
            solu[1]++;
        }
        else if (datos[i - 1] < datos[i] && datos[i + 1] < datos[i]) {
            solu[0]++;
        }
    }
    return solu;
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int numTemps;
    std::cin >> numTemps;
    std::vector<int> temps(numTemps);
    for (int i = 0; i < numTemps; i++) {
        std:: cin>>temps[i];
    }

    std::vector<int> sol = resolver(temps);
    // escribir sol
    for (int i = 0; i < sol.size(); i++) {
        std::cout << sol[i] << " ";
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