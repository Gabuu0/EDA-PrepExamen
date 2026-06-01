/*
Nombre completo:
DNI:
Usuario del juez:
Puesto de laboratorio:
Qué has conseguido hacer y qué no:

Tupla solución:sería el vector soluc cuyos valores indicarían a que zona han ido cada voluntario
por ejemplo, soluc[i] = j indicaría que el voluntario iesimo ha ido a limpiar la zona jesima

Marcadores: kilosPorArea

Ejemplo de aplicación de poda por estimación:

*/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

template <class T>
ostream& operator<<(ostream& out, vector<T> const& v) {
    for (auto& e : v) out << e << " ";
    return out;
}


// función que resuelve el problema
void resolver(vector<int>& soluc, int k, int n, int m, int l, vector<int>& kilosPorArea, vector<vector<int>> const& kilosPorVoluntario,const vector<int>& mayorKilosDesde,
    int zonasLimpiadas, int cantidadLimpiada, int& mayorCantidadLimpiada,int& mayorZonasLimpias) {
    for (int zona = 0; zona < m; zona++) {
        soluc[k] = zona;
        if (kilosPorArea[zona] != 0) {
            int aux = kilosPorArea[zona];
            kilosPorArea[zona] = max(0, (kilosPorArea[zona] - kilosPorVoluntario[k][zona]));
            cantidadLimpiada += aux - kilosPorArea[zona];
            if (kilosPorArea[zona] == 0) { zonasLimpiadas++; }
            if (k == n - 1) {
                if (zonasLimpiadas >= l && cantidadLimpiada > mayorCantidadLimpiada) {
                     mayorCantidadLimpiada = cantidadLimpiada; 
                     if (zonasLimpiadas > mayorZonasLimpias) mayorZonasLimpias = zonasLimpiadas;
                 } 
            }
            else {
                if (cantidadLimpiada + mayorKilosDesde[k + 1] > mayorCantidadLimpiada) {
                    resolver(soluc, k+1, n, m, l, kilosPorArea, kilosPorVoluntario, mayorKilosDesde, zonasLimpiadas, cantidadLimpiada, mayorCantidadLimpiada, mayorZonasLimpias);
                }
            }
            if (kilosPorArea[zona] == 0) { zonasLimpiadas--; }
            cantidadLimpiada -= aux - kilosPorArea[zona];
            kilosPorArea[zona] = aux;
        }
    }
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int n, m, l;
    cin >> n >> m >> l;
    vector<int> kilosPorArea(m);
    for (int i = 0; i < m; ++i) {
        cin >> kilosPorArea[i];
    }
    vector<vector<int>> kilosPorVoluntario(n, vector<int>(m));
    vector<int> mayorKilosDesde(n,INT_MIN);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            cin >> kilosPorVoluntario[i][j];
            if (kilosPorVoluntario[i][j] > mayorKilosDesde[i]) mayorKilosDesde[i] = kilosPorVoluntario[i][j];
        }

    for (int i = n - 2; i >= 0; i--)
        mayorKilosDesde[i] += mayorKilosDesde[i + 1];
    vector<int> soluc(n);
    int k = 0;
    int mayorCantidadLimpiada = 0;
    int mayorZonasLimpias = INT_MIN;
    resolver(soluc, k, n, m, l, kilosPorArea, kilosPorVoluntario, mayorKilosDesde, 0,0,mayorCantidadLimpiada,mayorZonasLimpias);
    if (mayorZonasLimpias < l) cout << "IMPOSIBLE" << endl;
    else cout << mayorCantidadLimpiada << endl;
}

//#define DOMJUDGE
int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("input1.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif
    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();

    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    //system("PAUSE");
#endif

    return 0;
}
