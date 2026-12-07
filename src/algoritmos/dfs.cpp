#include "algoritmos.h"

#include <stack>

using namespace std;

vector<vector<int>> dfs(const Grafo& grafo) {
    int n = static_cast<int>(grafo.size());
    vector<bool> visitado(n, false);
    vector<vector<int>> componentes;

    for (int i = 0; i < n; i++) {
        if (visitado[i]) {
            continue;
        }

        vector<int> recorrido;
        stack<int> pila;
        pila.push(i);

        while (!pila.empty()) {
            int actual = pila.top();
            pila.pop();

            if (visitado[actual]) {
                continue;
            }
            visitado[actual] = true;
            recorrido.push_back(actual);

            for (auto it = grafo[actual].rbegin(); it != grafo[actual].rend(); ++it) {
                if (!visitado[*it]) {
                    pila.push(*it);
                }
            }
        }
        componentes.push_back(recorrido);
    }
    return componentes;
}
