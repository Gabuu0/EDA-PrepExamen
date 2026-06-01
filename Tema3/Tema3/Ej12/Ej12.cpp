

#include <iostream>
#include <fstream>
#include <vector>
#include <climits>
using namespace std;



// función que resuelve el problema
void resolver(vector<int>& soluc, int k, int n, int m, int& mejorGasto, int gastoAcumulado,const vector<int>& menorGastoDesde,vector<int>& productosPorMercado,
                const vector <vector<int>>& precios) {
    for (int i = 0; i < m; i++) {
        soluc[k] = i;
        if (productosPorMercado[soluc[k]]<3 ) {
            productosPorMercado[soluc[k]]++;
            gastoAcumulado += precios[soluc[k]][k];
            if (k == n - 1) {
                if (gastoAcumulado < mejorGasto)  mejorGasto = gastoAcumulado;
            }
            else {
                int estimacionOpt = gastoAcumulado + menorGastoDesde[k + 1];
                if (estimacionOpt < mejorGasto) resolver(soluc, k+1, n, m, mejorGasto, gastoAcumulado, menorGastoDesde, productosPorMercado, precios);
            }
            gastoAcumulado -= precios[soluc[k]][k];
            productosPorMercado[soluc[k]]--;
        }
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int n, m, mejorGasto;
    cin >> m >> n;
    vector<vector<int>> precios(m, vector<int>(n));
    if(float(n/3) <= m){
        // Lectura de datos
        vector<int> preciosMasBajos(n,INT_MAX);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                cin >> precios[i][j];
                if (precios[i][j] < preciosMasBajos[j]) preciosMasBajos[j] = precios[i][j];
            }
        }
        for (int i = n - 2; i >= 0; --i) {
            preciosMasBajos[i] += preciosMasBajos[i + 1];
        }
        vector<int> productosPorMercado(m, 0);
        mejorGasto = INT_MAX;
        vector<int> soluc(n);
        resolver(soluc, 0, n, m,mejorGasto,0,preciosMasBajos,productosPorMercado,precios);
        cout << mejorGasto << endl;
    }
    else cout << "Sin solucion factible\n";
}

//#define DOMJUDGE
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
    //system("PAUSE");
#endif

    return 0;
}
