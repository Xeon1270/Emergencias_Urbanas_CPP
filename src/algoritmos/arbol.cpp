#include "algoritmos.h"

#include <stack>
#include <utility>

using namespace std;

ResultadoArbol verificarArbol(const Grafo& grafo) {
    int n = static_cast<int>(grafo.size());
    vector<bool> visitado(n, false);
    int componentes = 0;
    bool ciclos = false;
    int totalAristas = 0;

    for (const auto& vecinos : grafo) {
        totalAristas += static_cast<int>(vecinos.size());
    }
    totalAristas /= 2;

    for (int i = 0; i < n; i++) {
        if (visitado[i]) {
            continue;
        }
        componentes++;
        stack<pair<int, int>> pila;
        pila.push({i, -1});
        visitado[i] = true;

        while (!pila.empty()) {
            auto [actual, padre] = pila.top();
            pila.pop();

            for (int vecino : grafo[actual]) {
                if (!visitado[vecino]) {
                    visitado[vecino] = true;
                    pila.push({vecino, actual});
                } else if (vecino != padre) {
                    ciclos = true;
                }
            }
        }
    }

    bool conectado = n > 0 && componentes == 1;
    bool cumple = totalAristas == n - 1;
    return {conectado, ciclos, totalAristas, cumple, conectado && !ciclos};
}
