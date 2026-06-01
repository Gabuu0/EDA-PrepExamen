// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <set>
#include <vector>


// función que resuelve el problema
std::vector<int> resolver(int numero) {
    std::vector<int> solu;
    std::set<int> setAux;
    solu.push_back(numero);
    setAux.insert(numero);
    int x = numero;
    bool repe = false;
    if (numero != 1) {

        do {
            int aux = 0;
            while (x > 0) {
                aux += (x % 10)*(x % 10);
                x = x / 10;
            }
            x = aux;
            if (setAux.count(x) != 0) {
                repe = true;
            }
            setAux.insert(x);
            solu.push_back(x);
        } while (!repe && x != 1);
    }

    if (x == 1) {
        solu.push_back(1);
    }
    else {
        solu.push_back(0);
    }

    return solu;
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada

    int num;
    std::cin >> num;
    if (!std::cin) {
        return false;
    }


    std::vector<int> sol = resolver(num);

    // escribir sol
    for (int e : sol) {
        std::cout << e << " ";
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