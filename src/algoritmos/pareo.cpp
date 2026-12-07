#include "algoritmos.h"

#include <numeric>
#include <queue>

using namespace std;

int ancestroComun(int a, int b, const vector<int>& base,
                  const vector<int>& pareja, const vector<int>& padre) {
    int n = static_cast<int>(base.size());
    vector<bool> visto(n, false);

    while (true) {
        a = base[a];
        visto[a] = true;
        if (pareja[a] == -1) {
            break;
        }
        a = padre[pareja[a]];
    }

    while (true) {
        b = base[b];
        if (visto[b]) {
            return b;
        }
        b = padre[pareja[b]];
    }
}

void marcarCamino(int nodo, int baseFlor, int hijo, vector<bool>& enFlor,
                  const vector<int>& base, const vector<int>& pareja,
                  vector<int>& padre) {
    while (base[nodo] != baseFlor) {
        enFlor[base[nodo]] = true;
        enFlor[base[pareja[nodo]]] = true;
        padre[nodo] = hijo;
        hijo = pareja[nodo];
        nodo = padre[pareja[nodo]];
    }
}

bool buscarCaminoIncrementable(const Grafo& grafo, vector<int>& pareja, int raiz) {
    int n = static_cast<int>(grafo.size());
    vector<bool> usado(n, false);
    vector<int> padre(n, -1);
    vector<int> base(n);
    iota(base.begin(), base.end(), 0);

    queue<int> cola;
    cola.push(raiz);
    usado[raiz] = true;

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();

        for (int vecino : grafo[actual]) {
            if (base[actual] == base[vecino] || pareja[actual] == vecino) {
                continue;
            }

            if (vecino == raiz || (pareja[vecino] != -1 && padre[pareja[vecino]] != -1)) {
                int flor = ancestroComun(actual, vecino, base, pareja, padre);
                vector<bool> enFlor(n, false);
                marcarCamino(actual, flor, vecino, enFlor, base, pareja, padre);
                marcarCamino(vecino, flor, actual, enFlor, base, pareja, padre);

                for (int i = 0; i < n; i++) {
                    if (enFlor[base[i]]) {
                        base[i] = flor;
                        if (!usado[i]) {
                            usado[i] = true;
                            cola.push(i);
                        }
                    }
                }
            } else if (padre[vecino] == -1) {
                padre[vecino] = actual;
                if (pareja[vecino] == -1) {
                    int nodo = vecino;
                    while (nodo != -1) {
                        int anterior = padre[nodo];
                        int siguiente = pareja[anterior];
                        pareja[nodo] = anterior;
                        pareja[anterior] = nodo;
                        nodo = siguiente;
                    }
                    return true;
                }
                usado[pareja[vecino]] = true;
                cola.push(pareja[vecino]);
            }
        }
    }
    return false;
}

vector<int> pareoMaximo(const Grafo& grafo) {
    vector<int> pareja(grafo.size(), -1);
    for (int i = 0; i < static_cast<int>(grafo.size()); i++) {
        if (pareja[i] == -1) {
            buscarCaminoIncrementable(grafo, pareja, i);
        }
    }
    return pareja;
}
