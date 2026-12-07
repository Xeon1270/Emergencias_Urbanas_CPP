#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "datos.h"

#include <tuple>
#include <utility>
#include <vector>

struct ResultadoBipartito {
    bool esBipartito;
    bool esCompleto;
    std::vector<int> grupoA;
    std::vector<int> grupoB;
};

struct ResultadoArbol {
    bool conectado;
    bool tieneCiclos;
    int aristas;
    bool cumpleNMenosUno;
    bool esArbol;
};

struct ResultadoKruskal {
    std::vector<std::tuple<int, int, int>> aristas;
    int costoTotal;
    int componentes;
};

std::vector<std::vector<int>> bfs(const Grafo& grafo);
std::vector<std::vector<int>> dfs(const Grafo& grafo);
ResultadoBipartito bipartito(const Grafo& grafo);
ResultadoArbol verificarArbol(const Grafo& grafo);
std::pair<int, std::vector<int>> dijkstra(const Grafo& grafo, const Pesos& pesos,
                                          int origen, int destino);
ResultadoKruskal kruskal(const Grafo& grafo, const Pesos& pesos);
std::vector<int> pareoMaximo(const Grafo& grafo);

#endif
