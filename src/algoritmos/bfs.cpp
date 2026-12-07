#include "algoritmos.h"

#include <queue>

using namespace std;

vector<vector<int>> bfs(const Grafo& grafo) {
    int n = static_cast<int>(grafo.size());
    vector<bool> visitado(n, false);
    vector<vector<int>> componentes;

    for (int i = 0; i < n; i++) {
        if (visitado[i]) {
            continue;
        }

        vector<int> recorrido;
        queue<int> cola;
        cola.push(i);
        visitado[i] = true;

        while (!cola.empty()) {
            int actual = cola.front();
            cola.pop();
            recorrido.push_back(actual);

            for (int vecino : grafo[actual]) {
                if (!visitado[vecino]) {
                    visitado[vecino] = true;
                    cola.push(vecino);
                }
            }
        }
        componentes.push_back(recorrido);
    }
    return componentes;
}
