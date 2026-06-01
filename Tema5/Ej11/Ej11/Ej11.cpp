// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include "list_eda.h"
#include <algorithm>
// función que resuelve el problema
void adelantaSeg(list<char>& l,int pos, int lon, int k) {
    if (l.empty() || lon == 0 || k == 0 || pos - k < 0 || pos >= l.size()) return;


    int nuevaPos = pos - k;
    int ultSegPos = std::min(pos + lon -1,l.size()-1);

    list<char>::iterator iniSeg = l.begin();
    list<char>::iterator finSeg = l.begin();
    list<char>::iterator nuevoIniSeg = l.begin();
    list<char>::iterator act = l.begin();
    int i = 0;
    while (act != l.end()) {
        if (i == pos)iniSeg = act;
        if (i == nuevaPos) nuevoIniSeg = act;
        if(i  == ultSegPos) finSeg = act;
        i++;
        ++act;
    }

    act = iniSeg;
    ++finSeg;
    while (act != finSeg) {
        list<char>::iterator aux = act;
        l.insert(nuevoIniSeg, *act);
        act = l.erase(aux);
        
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int n, pos, lon, k;
    std::cin >> n >> pos >> lon >> k;

    list<char>lista;
    for (int i = 0; i < n; i++) {
        char x;
        std::cin >> x;
        lista.push_back(x);
    }

    adelantaSeg(lista, pos, lon , k);
    // escribir sol

    for (auto it = lista.begin(); it != lista.end(); ++it) {
        std::cout << *it << " ";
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