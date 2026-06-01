
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <algorithm>
using namespace std;


using DNI = string;

class carnet_puntos {
private:

    std::unordered_map<DNI, int> conductores;
    std::vector<int> conductoresPorPuntos= std::vector<int>(16);
public:
    carnet_puntos() {}

    // Complejidad: O(1)
    void nuevo(DNI const& conductor) {
        if(conductores.count(conductor)!=0)
            throw std::domain_error("Conductor duplicado");
        conductores[conductor] = 15;
        conductoresPorPuntos[consultar(conductor)]++;
    }

    // Complejidad:O(1)
    void quitar(DNI const& conductor, int puntos) {
        if(conductores.count(conductor) ==0)
            throw std::domain_error("Conductor inexistente");
        conductoresPorPuntos[consultar(conductor)]--;
        conductores[conductor] = std::max(0, conductores[conductor] - puntos);
        conductoresPorPuntos[consultar(conductor)]++;
    }

    // Complejidad:
    int consultar(DNI const& conductor) const {
        if (conductores.count(conductor) == 0)
            throw std::domain_error("Conductor inexistente");
        return conductores.at(conductor);
    }

    // Complejidad:
    int cuantos_con_puntos(int puntos) const {
        if(puntos < 0 || puntos > 15)
            throw std::domain_error("Puntos no validos");
       
        return conductoresPorPuntos[puntos];
    }
};

bool resuelveCaso() {
    std::string orden, dni;
    int punt;
    std::cin >> orden;
    if (!std::cin)
        return false;

    carnet_puntos dgt;

    while (orden != "FIN") {
        try {
            if (orden == "nuevo") {
                cin >> dni;
                dgt.nuevo(dni);
            }
            else if (orden == "quitar") {
                cin >> dni >> punt;
                dgt.quitar(dni, punt);
            }
            else if (orden == "consultar") {
                cin >> dni;
                punt = dgt.consultar(dni);
                cout << "Puntos de " << dni << ": " << punt << '\n';
            }
            else if (orden == "cuantos_con_puntos") {
                cin >> punt;
                int cuantos = dgt.cuantos_con_puntos(punt);
                cout << "Con " << punt << " puntos hay " << cuantos << '\n';
            }
            else
                cout << "OPERACION DESCONOCIDA\n";
        }
        catch (std::domain_error e) {
            std::cout << "ERROR: " << e.what() << '\n';
        }
        std::cin >> orden;
    }
    std::cout << "---\n";
    return true;
}


int main() {
    // ajuste para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
   // _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    std::ifstream in("datos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    while (resuelveCaso());

    // restablecimiento de cin
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    //system("pause");
#endif
    return 0;
}
