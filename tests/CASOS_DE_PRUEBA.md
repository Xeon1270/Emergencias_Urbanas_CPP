# Casos de prueba manuales — Emergencias Urbanas

**Método:** ejecución de la aplicación de escritorio y comparación entre el resultado mostrado y el esperado. No se utiliza CTest.

## Pruebas realizadas en Windows y documentadas con capturas

| ID | Operación y datos | Resultado observado | Evidencia |
|---|---|---|---|
| T01 | BFS con la ciudad original | 2 componentes: 0-17 y 18-19 | `docs/evidencias/01_BFS.png` |
| T02 | DFS con la ciudad original | 2 componentes, distinto orden de visita | `docs/evidencias/02_DFS.png` |
| T03 | Comprobar bipartición | No es bipartita | `docs/evidencias/03_Bipartito.png` |
| T04 | Verificar si es árbol | No es árbol, tiene ciclos y no está conectada | `docs/evidencias/04_Arbol.png` |
| T05 | Dijkstra de 0 a 17 | 0-7-15-17; 12 min | `docs/evidencias/05_Dijkstra.png` |
| T06 | Dijkstra de 0 a 19 | Ruta inexistente | `docs/evidencias/06_Sin_Ruta.png` |
| T07 | Kruskal con costos iniciales | Bosque de 2 componentes; costo 810 miles de pesos | `docs/evidencias/07_Kruskal.png` |
| T08 | Pareo máximo inicial | 4 de 5 incidentes cubiertos | `docs/evidencias/08_Pareo.png` |
| T09 | Bloquear 0-7 y ejecutar Dijkstra de 0 a 7 | 0-4-7; 7 min (antes: 3 min) | `docs/evidencias/09_Calle_Bloqueada.png` |
| T10 | Restablecer; agregar 17-18; ejecutar pareo | 32 calles, 1 componente, 5 de 5 incidentes | `docs/evidencias/10_Sector_Conectado.png` |
| T11 | Mostrar la lista de adyacencia | Vecinos y pesos de los vértices | `docs/evidencias/11_Conexiones.png` |

## Casos adicionales para prueba manual — no registrados como ejecutados

Estos ejemplos pequeños ilustran el comportamiento esperado de cada algoritmo. La interfaz actual opera sobre la ciudad incorporada y **no permite capturar un grafo arbitrario**; para ejecutarlos se necesitaría una función de prueba adicional o cambiar temporalmente los datos de código.

| Algoritmo | Caso sencillo, resultado esperado | Caso límite o negativo, resultado esperado |
|---|---|---|
| BFS | Cadena 0-1-2: visita los tres nodos | Nodo aislado: segunda componente |
| DFS | Cadena 0-1-2: alcanza los tres nodos | Desconectado: recorrido por componentes |
| Bipartito | Cadena de tres nodos: sí bipartito | Triángulo: no bipartito |
| Árbol | Cadena de tres nodos: sí árbol | Triángulo: no es árbol |
| Dijkstra | Arista 0-1 peso 4: ruta costo 4 | Sin conexión: ruta inexistente |
| Kruskal | Triángulo de costos 2, 3, 9: seleccionar 2 y 3 | Desconectado: bosque mínimo |
| Edmonds | Dos recursos compatibles con dos incidentes: pareo de 2 | Un recurso para dos incidentes: pareo de 1 |

Los tiempos y costos son simulados. Los resultados de la sección anterior están respaldados por capturas proporcionadas por el equipo.
