
#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
using namespace std;



bool esValida(const vector<int>& soluc, int k, const vector<bool>& elegidos,const vector<vector<bool>>&  consentimientos) {
    return (!elegidos[soluc[k]] && (k == 0 || consentimientos[soluc[k]][soluc[k-1]]));
} 
// función que resuelve el problema
void resolver(vector<int>& soluc, int k, int n,int ingresos,int& mejoresIngresos,vector<bool>& elegidos,
                const vector<vector<int>>& beneficios, const vector<vector<bool>>& consentimientos,const vector<int>& mejoresBeneficiosDesde) {
    for (int i = 0; i < n; ++i) {
        soluc[k] = i;
        if (esValida(soluc, k, elegidos, consentimientos)) {
            ingresos += beneficios[i][k];
            elegidos[i] = true;
            if (k == n - 1) { if (ingresos > mejoresIngresos) mejoresIngresos = ingresos; }
            else if(ingresos + mejoresBeneficiosDesde[k+1] > mejoresIngresos) {
                resolver(soluc, k + 1, n, ingresos, mejoresIngresos, elegidos, beneficios, consentimientos, mejoresBeneficiosDesde);
            }
            ingresos -= beneficios[i][k];
            elegidos[i] = false;
        }
    }
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int n;
    cin >> n;
    vector<vector<int>> beneficios(n, vector<int>(n));
    vector<vector<bool>> consentimientos(n, vector<bool>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> beneficios[i][j];

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            int b;
            cin >> b;
            consentimientos[i][j] = b;
        }

    vector<int> maxBenefs(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (beneficios[j][i] > maxBenefs[i]) maxBenefs[i] = beneficios[j][i];
        }
    }
    vector<int> mejoresBeneficios(n);
    mejoresBeneficios[n - 1] = maxBenefs[n - 1];
    for (int i = n-2; i >= 0; i--) {
        mejoresBeneficios[i] += mejoresBeneficios[i + 1];
    }


    vector<int>soluc(n);
    int k = 0;
    int ingresos = 0;
    int mejoresIngresos = -1;
    vector<bool> elegidos(n);
    resolver(soluc,k,n,ingresos,mejoresIngresos,elegidos,beneficios,consentimientos, mejoresBeneficios);
    if (mejoresIngresos == -1)cout << "NEGOCIA CON LOS ARTISTAS\n";
    else cout << mejoresIngresos << endl;
    // salida
}

//#define DOMJUDGE
int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("input3.txt");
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
