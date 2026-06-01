

#include <iostream>
#include <fstream>
#include <vector>
#include <climits>
#include <utility>
using namespace std;

const int NUM_MONEDAS = 8;
const int valores[NUM_MONEDAS] = { 1,2,5,10,20,50,100,200 };




// función que resuelve el problema
void resolver(vector<int>& soluc, int precio, int n , int k, int monedasUsadas ,int& maxMonedasUsadas, int precioAcumulado, int* monedas) {
    for (int i = 0; i <= monedas[k]; ++i) {
        soluc[k] = i;
        precioAcumulado += i * valores[k];
        monedasUsadas += i;
        if (precioAcumulado <= precio) {
            if (precioAcumulado == precio) { if (monedasUsadas > maxMonedasUsadas) maxMonedasUsadas = monedasUsadas ; }
            else if(k < n-1) {
                int estimacionOpt = (precio - precioAcumulado) / valores[k + 1];
                if ( monedasUsadas+estimacionOpt > maxMonedasUsadas) {
                    resolver(soluc, precio, n, k + 1, monedasUsadas, maxMonedasUsadas, precioAcumulado, monedas);
                }
            }
        }
        precioAcumulado -= i*valores[k];
        monedasUsadas -= i;
    }
}


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    int precio;
    int monedas[NUM_MONEDAS];
    cin >> precio;
    for (int i = 0; i < NUM_MONEDAS; ++i) 
        cin >> monedas[i];
    vector<int> soluc(NUM_MONEDAS);
    int maxMonedasUsadas = -1;
    resolver(soluc,precio,NUM_MONEDAS,0,0,maxMonedasUsadas,0,monedas);
    // Mostrar salida
    if (maxMonedasUsadas >=0)  cout << maxMonedasUsadas << endl;
    else  cout << "IMPOSIBLE" << endl;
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
