# Casos de prueba del sistema de emergencias urbanas

La validación se realizó en dos niveles: comprobaciones directas de los algoritmos C++ y pruebas integradas desde la interfaz gráfica en Windows.

## 1. Comprobaciones de algoritmos

Se compilaron los siete módulos del núcleo junto con `pruebas_algoritmos.cpp` y se ejecutaron **34 comprobaciones: 34 aprobadas y 0 fallidas**. Los resultados individuales figuran en `RESULTADOS_PRUEBAS.txt`.

| Algoritmo | Comprobaciones aprobadas | Casos evaluados |
|---|---:|---|
| BFS | 4 | Cadena, vértice aislado, grafo vacío, ciudad simulada |
| DFS | 4 | Cadena, vértice aislado, grafo vacío, ciudad simulada |
| Bipartición | 5 | Cadena, triángulo, arista con vértice aislado, bipartito completo, ciudad simulada |
| Árbol | 5 | Cadena, triángulo, grafo desconectado, vértice único, ciudad simulada |
| Dijkstra | 6 | Ruta ponderada, destino aislado, origen igual a destino, índice inválido, ruta urbana, destino urbano aislado |
| Kruskal | 4 | Triángulo ponderado, grafo desconectado, vértice único, ciudad simulada |
| Edmonds | 6 | Dos parejas, un recurso para dos incidentes, vértice aislado, triángulo, ciudad inicial, ciudad conectada |
| **Total** | **34** | **Sin fallos** |

Compilación y ejecución desde la raíz del repositorio en un sistema con `g++`:

```bash
g++ -std=c++17 -O2 -Isrc -Isrc/algoritmos tests/pruebas_algoritmos.cpp src/datos.cpp src/algoritmos/*.cpp -o pruebas_algoritmos
./pruebas_algoritmos
```

No se utiliza CTest ni ninguna biblioteca adicional de pruebas.

## 2. Pruebas integradas en Windows

| ID | Operación | Resultado observado | Archivo |
|---|---|---|---|
| T01 | BFS, ciudad inicial | Dos componentes | `docs/evidencias/01_BFS.png` |
| T02 | DFS, ciudad inicial | Dos componentes | `docs/evidencias/02_DFS.png` |
| T03 | Verificación de bipartición | No bipartita | `docs/evidencias/03_Bipartito.png` |
| T04 | Verificación de árbol | No es árbol; contiene ciclos | `docs/evidencias/04_Arbol.png` |
| T05 | Dijkstra entre 0 y 17 | Ruta 0–7–15–17; 12 minutos | `docs/evidencias/05_Dijkstra.png` |
| T06 | Dijkstra entre 0 y 19 | No existe ruta | `docs/evidencias/06_Sin_Ruta.png` |
| T07 | Kruskal | Bosque mínimo de costo 810 mil pesos simulados | `docs/evidencias/07_Kruskal.png` |
| T08 | Edmonds, ciudad inicial | Cuatro de cinco incidentes asignados | `docs/evidencias/08_Pareo.png` |
| T09 | Bloquear calle 0–7; aplicar Dijkstra entre 0 y 7 | Nueva ruta 0–4–7; 7 minutos | `docs/evidencias/09_Calle_Bloqueada.png` |
| T10 | Conectar los sectores 17–18; ejecutar Edmonds | Un sector; cinco incidentes asignados | `docs/evidencias/10_Sector_Conectado.png` |
| T11 | Mostrar conexiones | Lista de adyacencia ponderada | `docs/evidencias/11_Conexiones.png` |

## 3. Alcance de los datos

Los pesos y los incidentes del escenario son simulados. Las tablas de `data/` documentan los datos iniciales, pero el programa los obtiene de `src/datos.cpp`. La versión actual no importa grafos desde CSV ni modela congestión vial en tiempo real.
