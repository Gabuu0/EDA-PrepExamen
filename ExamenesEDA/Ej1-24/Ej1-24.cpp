/*
Nombre completo:
DNI:
Usuario del juez:
Puesto de laboratorio:
Qué has conseguido hacer y qué no:
*/


#include <iostream>
#include <iomanip>
#include <fstream>
#include "list_eda.h"

using namespace std;


// función que resuelve el problema y justificación del coste

template <class T>
class list_plus : public list<T> {
    using Nodo = typename list<T>::Nodo;

public:
    void partition(int pivote) {
        Nodo* menoresIni = nullptr;
        Nodo* menoresFin = nullptr;
        Nodo* mayoresIni = nullptr;
        Nodo* mayoresFin = nullptr;

        Nodo* act = this->fantasma->sig;

        while (act != this->fantasma) {
            Nodo* aux = act->sig;
            Nodo* aux2;
            act->sig = nullptr;

            if (act->elem <= pivote) {
                if (menoresIni == nullptr) {
                    menoresIni = act;
                    menoresFin = act;
                }
                else {
                    aux2 = menoresFin;
                    menoresFin->sig = act;
                    menoresFin = act;
                    menoresFin->ant = aux2;
                }
            }
            else {
                if (mayoresIni == nullptr) {
                    mayoresIni = act;
                    mayoresFin = act;
                }
                else {
                    aux2 = mayoresFin;
                    mayoresFin->sig = act;
                    mayoresFin = act;
                    mayoresFin->ant = aux2;
                }
            }

            act = aux;
        }

        if (menoresIni != nullptr) {
            this->fantasma->sig = menoresIni;
            menoresIni->ant = this->fantasma;
            if (mayoresIni != nullptr) {
                this->fantasma->ant = mayoresFin;
                mayoresFin->sig = this->fantasma;
                menoresFin->sig = mayoresIni;
                mayoresIni->ant = menoresFin;
            }
            else {
                this->fantasma->ant = menoresFin;
                menoresFin->sig = this->fantasma;
            }
        }
        else if (mayoresIni != nullptr) {
            this->fantasma->sig = mayoresIni;
            this->fantasma->ant = mayoresFin;
            mayoresIni->ant = this->fantasma;
            mayoresFin->sig = this->fantasma;
           
        }else {
            this->fantasma->sig = this->fantasma;
            this->fantasma->ant = this->fantasma;
        }
    }

};


// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    int e, n, pivote;
    list_plus<int> l;

    // leer los datos de la entrada
    cin >> n >> pivote;
    if (!cin) return false;

    for (int i = 1; i <= n; ++i) {
        cin >> e;
        l.push_back(e);
    }

    l.partition(pivote);

    // Le damos una vuelta para comprobar que la lista está bien formada
    for (int i = 0; i < l.size(); ++i) {
        e = l.back();
        l.pop_back();
        l.push_front(e);
    }

    // Ahora imprimimos la lista y de paso la dejamos vacía (tb para probar su consistencia)
    while (!l.empty()) {
        cout << l.front() << " ";
        l.pop_front();
    }
    cout << endl;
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