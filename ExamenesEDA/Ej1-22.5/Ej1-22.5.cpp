#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <climits>
using namespace std;

template <class T>
ostream& operator<<(ostream& out, const vector<T>& v) {
    for (auto e : v) out << e;
    return out;
}

bool esValida(int k, int t,int n,  const vector<int>& soluc, const vector<vector<bool>>& tareasAlumnos, const vector<int>& cantidadTareasAlumnos) {
    return (k == 0 || ((soluc[k - 1] < soluc[k]&&k%2 !=0) && cantidadTareasAlumnos[soluc [k]] < t && !tareasAlumnos[soluc[k]][k / 2] && k < n)||
        cantidadTareasAlumnos[soluc[k]] < t && !tareasAlumnos[soluc[k]][k / 2] && k < n);
}


// función que resuelve el problema
void resolver(vector<int>& soluc, int n, int a, int t, int k, vector<int>& cantidadTareasAlumnos, vector<vector<bool>>& tareasAlumnos, int tareasAsignadas, int preferenciaAcumulada,
    int& mejorPreferencia, const  vector<vector<int>>& preferencias, int mejorPreferenciaPosible) {
    for (int alumno = 0; alumno < a; alumno++) {
        soluc[k] = alumno;
        if (cantidadTareasAlumnos[alumno] < t && !tareasAlumnos[alumno][k / 2] && tareasAsignadas < n * 2) {
            cantidadTareasAlumnos[alumno]++;
            tareasAlumnos[alumno][k / 2] = true;
            tareasAsignadas++;
            preferenciaAcumulada += preferencias[alumno][k / 2];

            if (tareasAsignadas == n * 2) {
                if (preferenciaAcumulada > mejorPreferencia) {
                    mejorPreferencia = preferenciaAcumulada; 
                }
            }
            else {
                //cota
                resolver(soluc, n, a, t, k + 1, cantidadTareasAlumnos, tareasAlumnos, tareasAsignadas, preferenciaAcumulada, mejorPreferencia, preferencias, mejorPreferenciaPosible);
            }
            tareasAsignadas--;
            preferenciaAcumulada -= preferencias[alumno][k / 2];
            tareasAlumnos[alumno][k / 2] = false;
            cantidadTareasAlumnos[alumno]--;
        }
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n, a, t,mejorPreferenciaPosible = INT_MIN;
    cin >> n >> a >> t;
    if (n == 0 && a == 0 && t == 0) return false;
    vector<vector<int>> preferencias(a, vector<int>(n));
    for (int i = 0; i < a; ++i)
        for (int j = 0; j < n; ++j) {
            cin >> preferencias[i][j];
            if (preferencias[i][j] > mejorPreferenciaPosible) mejorPreferenciaPosible = preferencias[i][j];
        }
    vector<int> cantidadTareasAlumnos(a, 0);
    vector<vector<bool>> tareasAlumnos(a, vector<bool>(n,false));
    vector<int> soluc(n*2, 0);
    int mejorPreferencia = 0;
    resolver(soluc,n,a,t,0, cantidadTareasAlumnos, tareasAlumnos,0,0,mejorPreferencia,preferencias,mejorPreferenciaPosible);
    // Imprimir solucion
    std::cout << mejorPreferencia << std::endl;
    return true;
}

//#define DOMJUDGE
int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("input1.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif

    while (resuelveCaso())
        ;

    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    //system("PAUSE");
#endif

    return 0;
}
