// Gabriel Garcia Bazán
// EDA-GDV27


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>


// función que resuelve el problema
int buscarUltimoConsecutivo(std::vector<int>& sec,int ini, int fin) {
    int n = fin - ini;
    if (n == 1) {
        return sec[ini];
    }
    if (n == 2) {
        if (sec[ini] + 1 == sec[ini + 1]) {
            return sec[ini + 1];
        }
        else {
            return sec[ini];
        }
    }
    int min = sec[ini];
    int mit = (ini + fin) / 2;

    if (sec[mit] == sec[ini] + (mit-ini)) return buscarUltimoConsecutivo(sec,mit,fin);
    else return buscarUltimoConsecutivo(sec,ini,mit);

}

// Resuelve un caso de prueba, leyendo de la eniftrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int numDatos;
    std::cin >> numDatos;
    std::vector<int> datos;
    
    for (int i = 0; i < numDatos; i++) {
        int x;
        std::cin >> x;
        datos.push_back(x);
    }

    int sol = buscarUltimoConsecutivo(datos,0,datos.size());
    // escribir sol
    std::cout << sol << std::endl;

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