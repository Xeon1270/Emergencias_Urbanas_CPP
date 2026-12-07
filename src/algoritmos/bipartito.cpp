#include "algoritmos.h"

#include <queue>

using namespace std;

ResultadoBipartito bipartito(const Grafo& grafo) {
    int n = static_cast<int>(grafo.size());
    vector<int> color(n, -1);

    for (int i = 0; i < n; i++) {
        if (color[i] != -1) {
            continue;
        }

        queue<int> cola;
        cola.push(i);
        color[i] = 0;

        while (!cola.empty()) {
            int actual = cola.front();
            cola.pop();

            for (int vecino : grafo[actual]) {
                if (color[vecino] == -1) {
                    color[vecino] = 1 - color[actual];
                    cola.push(vecino);
                } else if (color[vecino] == color[actual]) {
                    return {false, false, {}, {}};
                }
            }
        }
    }

    vector<int> grupoA, grupoB;
    int totalAristas = 0;
    for (int i = 0; i < n; i++) {
        if (color[i] == 0) {
            grupoA.push_back(i);
        } else {
            grupoB.push_back(i);
        }
        totalAristas += static_cast<int>(grafo[i].size());
    }

    totalAristas /= 2;
    bool completo = !grupoA.empty() && !grupoB.empty() &&
                    totalAristas == static_cast<int>(grupoA.size() * grupoB.size());
    return {true, completo, grupoA, grupoB};
}
