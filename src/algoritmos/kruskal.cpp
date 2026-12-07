#include "algoritmos.h"

#include <algorithm>
#include <numeric>

using namespace std;

ResultadoKruskal kruskal(const Grafo& grafo, const Pesos& pesos) {
    int n = static_cast<int>(grafo.size());
    vector<int> conjunto(n);
    iota(conjunto.begin(), conjunto.end(), 0);

    auto representante = [&](int nodo) {
        while (conjunto[nodo] != nodo) {
            conjunto[nodo] = conjunto[conjunto[nodo]];
            nodo = conjunto[nodo];
        }
        return nodo;
    };

    vector<tuple<int, int, int>> aristas;
    for (const auto& entrada : pesos) {
        int a = entrada.first.first;
        int b = entrada.first.second;
        aristas.push_back({entrada.second, a, b});
    }
    sort(aristas.begin(), aristas.end());

    ResultadoKruskal resultado;
    resultado.costoTotal = 0;
    resultado.componentes = n;

    for (auto [costo, a, b] : aristas) {
        int raizA = representante(a);
        int raizB = representante(b);
        if (raizA != raizB) {
            conjunto[raizA] = raizB;
            resultado.aristas.push_back({a, b, costo});
            resultado.costoTotal += costo;
            resultado.componentes--;
        }
    }
    return resultado;
}
