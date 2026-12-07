#include "algoritmos.h"

#include <algorithm>
#include <limits>

using namespace std;

pair<int, vector<int>> dijkstra(const Grafo& grafo, const Pesos& pesos,
                                int origen, int destino) {
    int n = static_cast<int>(grafo.size());
    const int infinito = numeric_limits<int>::max() / 4;

    if (origen < 0 || destino < 0 || origen >= n || destino >= n) {
        return {infinito, {}};
    }

    vector<int> distancias(n, infinito);
    vector<int> padres(n, -1);
    vector<bool> visitados(n, false);
    distancias[origen] = 0;

    for (int paso = 0; paso < n; paso++) {
        int actual = -1;
        for (int i = 0; i < n; i++) {
            if (!visitados[i] && (actual == -1 || distancias[i] < distancias[actual])) {
                actual = i;
            }
        }
        if (actual == -1 || distancias[actual] == infinito) {
            break;
        }
        visitados[actual] = true;

        for (int vecino : grafo[actual]) {
            int a = min(actual, vecino);
            int b = max(actual, vecino);
            auto it = pesos.find({a, b});
            if (it == pesos.end() || it->second < 0) {
                continue;
            }
            int nuevo = distancias[actual] + it->second;
            if (!visitados[vecino] && nuevo < distancias[vecino]) {
                distancias[vecino] = nuevo;
                padres[vecino] = actual;
            }
        }
    }

    if (distancias[destino] == infinito) {
        return {infinito, {}};
    }

    vector<int> ruta;
    for (int actual = destino; actual != -1; actual = padres[actual]) {
        ruta.push_back(actual);
    }
    reverse(ruta.begin(), ruta.end());
    return {distancias[destino], ruta};
}
