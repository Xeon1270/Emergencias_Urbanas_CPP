#include "datos.h"
#include "algoritmos/algoritmos.h"

#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

int aprobadas = 0;
int fallidas = 0;

void comprobar(const string& nombre, bool condicion) {
    cout << (condicion ? "APROBADA" : "FALLIDA") << " | " << nombre << '\n';
    if (condicion) aprobadas++;
    else fallidas++;
}

void conectar(Grafo& grafo, int a, int b) {
    grafo[a].push_back(b);
    grafo[b].push_back(a);
}

int cantidadParejas(const vector<int>& pareja) {
    int total = 0;
    for (int x : pareja) if (x != -1) total++;
    return total / 2;
}

int cobertura(const Datos& datos) {
    int u = static_cast<int>(datos.unidades.size());
    int k = static_cast<int>(datos.incidentes.size());
    Grafo compatibilidad(u + k);
    for (int i = 0; i < u; ++i) {
        auto& recurso = datos.unidades[i];
        if (!recurso.disponible) continue;
        for (int j = 0; j < k; ++j) {
            auto& incidente = datos.incidentes[j];
            if (recurso.tipo != incidente.tipo) continue;
            auto ruta = dijkstra(datos.ciudad.grafo, datos.ciudad.tiempos,
                                 recurso.ubicacion, incidente.ubicacion);
            if (!ruta.second.empty()) conectar(compatibilidad, i, u + j);
        }
    }
    return cantidadParejas(pareoMaximo(compatibilidad));
}

int main() {
    Grafo cadena(3);
    conectar(cadena, 0, 1);
    conectar(cadena, 1, 2);
    Grafo desconectado(3);
    conectar(desconectado, 0, 1);
    Grafo triangulo = cadena;
    conectar(triangulo, 0, 2);
    Grafo vacio;
    Grafo unico(1);

    comprobar("BFS: cadena de tres vertices", bfs(cadena) == vector<vector<int>>{{0, 1, 2}});
    comprobar("BFS: vertice aislado", bfs(desconectado).size() == 2);
    comprobar("BFS: grafo vacio", bfs(vacio).empty());
    comprobar("BFS: ciudad con dos sectores", bfs(cargarDatos().ciudad.grafo).size() == 2);

    comprobar("DFS: cadena de tres vertices", dfs(cadena) == vector<vector<int>>{{0, 1, 2}});
    comprobar("DFS: vertice aislado", dfs(desconectado).size() == 2);
    comprobar("DFS: grafo vacio", dfs(vacio).empty());
    comprobar("DFS: ciudad con dos sectores", dfs(cargarDatos().ciudad.grafo).size() == 2);

    comprobar("Bipartito: cadena", bipartito(cadena).esBipartito);
    comprobar("Bipartito: triangulo", !bipartito(triangulo).esBipartito);
    comprobar("Bipartito: enlace mas vertice aislado", bipartito(desconectado).esBipartito && !bipartito(desconectado).esCompleto);
    Grafo dos(2); conectar(dos, 0, 1);
    comprobar("Bipartito: K(1,1) sin nodos aislados", bipartito(dos).esCompleto);
    comprobar("Bipartito: ciudad", !bipartito(cargarDatos().ciudad.grafo).esBipartito);

    comprobar("Arbol: cadena", verificarArbol(cadena).esArbol);
    comprobar("Arbol: triangulo", !verificarArbol(triangulo).esArbol && verificarArbol(triangulo).tieneCiclos);
    comprobar("Arbol: grafo desconectado", !verificarArbol(desconectado).esArbol);
    comprobar("Arbol: vertice unico", verificarArbol(unico).esArbol);
    comprobar("Arbol: ciudad", !verificarArbol(cargarDatos().ciudad.grafo).esArbol);

    Pesos pesos = {{{0,1},4},{{1,2},3}};
    comprobar("Dijkstra: cadena con pesos", dijkstra(cadena,pesos,0,2).first==7 && dijkstra(cadena,pesos,0,2).second==vector<int>({0,1,2}));
    comprobar("Dijkstra: destino aislado", dijkstra(desconectado,{{{0,1},4}},0,2).second.empty());
    comprobar("Dijkstra: mismo origen y destino", dijkstra(cadena,pesos,1,1).first==0 && dijkstra(cadena,pesos,1,1).second==vector<int>({1}));
    comprobar("Dijkstra: origen fuera de rango", dijkstra(cadena,pesos,-1,2).second.empty());
    Datos datos = cargarDatos();
    comprobar("Dijkstra: ciudad de 0 a 17", dijkstra(datos.ciudad.grafo,datos.ciudad.tiempos,0,17).first==12 && dijkstra(datos.ciudad.grafo,datos.ciudad.tiempos,0,17).second==vector<int>({0,7,15,17}));
    comprobar("Dijkstra: ciudad de 0 a 19 sin ruta", dijkstra(datos.ciudad.grafo,datos.ciudad.tiempos,0,19).second.empty());

    Pesos costo = {{{0,1},2},{{1,2},3},{{0,2},9}};
    comprobar("Kruskal: triangulo minimo", kruskal(triangulo,costo).costoTotal==5 && kruskal(triangulo,costo).aristas.size()==2);
    comprobar("Kruskal: grafo desconectado", kruskal(desconectado,{{{0,1},2}}).componentes==2);
    comprobar("Kruskal: vertice unico", kruskal(unico,{}).componentes==1 && kruskal(unico,{}).aristas.empty());
    comprobar("Kruskal: ciudad costo 810", kruskal(datos.ciudad.grafo,datos.ciudad.costos).costoTotal==810 && kruskal(datos.ciudad.grafo,datos.ciudad.costos).componentes==2);

    Grafo dosParejas(4); conectar(dosParejas,0,2);conectar(dosParejas,1,3);
    comprobar("Edmonds: dos recursos dos incidentes", cantidadParejas(pareoMaximo(dosParejas))==2);
    Grafo unRecurso(3);conectar(unRecurso,0,1);conectar(unRecurso,0,2);
    comprobar("Edmonds: un recurso para dos incidentes", cantidadParejas(pareoMaximo(unRecurso))==1);
    comprobar("Edmonds: vertice aislado", cantidadParejas(pareoMaximo(unico))==0);
    comprobar("Edmonds: grafo general triangular", cantidadParejas(pareoMaximo(triangulo))==1);
    comprobar("Edmonds: cuatro incidentes cubiertos", cobertura(datos)==4);
    agregarCalle(datos.ciudad,17,18,5,100);
    comprobar("Edmonds: cinco incidentes tras conectar sector", cobertura(datos)==5);

    cout << "\nTOTAL: " << aprobadas << " aprobadas, " << fallidas << " fallidas\n";
    return fallidas == 0 ? 0 : 1;
}
