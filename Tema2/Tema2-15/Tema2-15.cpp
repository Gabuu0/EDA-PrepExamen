//Gabriel Garcia Bazan
//EDA-GDV27


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

// función que resuelve el problema
//Tiene una complejidad de O(log(n)) con n siendo el tamaño del vector de datos, esto es porque 
//cada vez va dividiendo en 2 la cantidad de elementos que comprobar, por tanto hace log(n) llamadas recursivas.
int resolver(std::vector<int> datos, int ini, int fin, int incremento) {

    if (incremento == 0) return 0;

    int med = (ini +fin)/2;
    if (fin - ini > 1) {

    if ((datos[med] - datos[med - 1]) == incremento) return med;
    else if ((datos[med] - datos[med - 1]) < incremento) return resolver(datos, med, fin, incremento);
    else return resolver(datos, ini, med, incremento);
    }
    return -1;
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int incremento, years;
    std::cin >> incremento >> years;
    std::vector<int> salarios(years);
    for (int& e : salarios) {
        std::cin >> e;
    }
    int ini = 0, fin = years;
    int sol = resolver(salarios,ini,fin, incremento);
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