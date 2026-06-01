//Gabriel Garcia Bazan
//EDA-GDV27


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
using namespace std;

//Cuestion: el orden minimo de complejidad sería de (n*log n + m*log m) + (N*log M) +(M*log N) esto sería
//porque a la complejidad del algoritmo actual habría que sumarle la complejidad de ordenar los dos vectores

// función que resuelve el problema
//esta funcion tendria una complejidad de (N*log M) +(M*log N) en el caso peor de que todos sean comunes
void comparaListados(vector<string> const& eda, vector<string> const& tpv,
    vector<string>& comunes, vector<string>& soloEda, vector<string>& soloTpv) {
    int c, sE, sT,j,i;
    c = sE = sT = j = i = 0;

    //en este bucle se ejecutan N(eda.size) veces * log M(tpv.size)
    // esto es porque por cada elemento de eda se realiza una busqueda binaria en tpv
    while(i<eda.size()) {
        bool encontrado= false;
        int med, ini = 0, fin = tpv.size() - 1;
        while (ini <= fin&& !encontrado) {
            med = (ini+fin)/2;
            if (eda[i] == tpv[med]) {
                comunes.resize(c+1);
                comunes[c] = eda[i];
                c++;
                encontrado = true;
            }
            else if (eda[i] <tpv[med]) {
                fin = med - 1;
            }
            else if (eda[i] >tpv[med]) {
                ini = med + 1;
            }
        }
        if (!encontrado) {
            soloEda.resize(sE + 1);
            soloEda[sE] = eda[i];
            sE++;
        }
        i++;
    }


    soloTpv.resize(tpv.size()-comunes.size());

    //en este bucle se ejecutan en el peor caso (en el que todos sean comunes) M * log N iteraciones
    //al igual que en el anterior bucle se realiza M veces log N iteraciones en el peor caso
    while (j < tpv.size()) {
        bool encontrado = false;
        int med, ini = 0, fin = comunes.size() - 1;
        while (ini <= fin && !encontrado) {
            med = (ini + fin) / 2;
            if (tpv[j] == comunes[med]) {
                encontrado = true;
            }
            else if (tpv[j] < comunes[med]) {
                fin = med - 1;
            }
            else if (tpv[j] > comunes[med]) {
                ini = med + 1;
            }
        }
        if (!encontrado) {
            soloTpv[sT] = tpv[j];
            sT++;
        }
        j++;
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int n;
    cin >> n;
    vector<string> eda(n);
    vector<string> comunes;
    vector<string> soloEda;
    vector<string> soloTpv;
    for (string& e : eda) cin >> e;
    cin >> n;
    vector<string> tpv(n);
    for (string& e : tpv) cin >> e;
    comparaListados(eda, tpv, comunes, soloEda, soloTpv);
    for (string& e : comunes) cout << e << " ";
    cout << endl;
    for (string& e : soloEda) cout << e << " ";
    cout << endl;
    for (string& e : soloTpv) cout << e << " ";
    cout << endl;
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
