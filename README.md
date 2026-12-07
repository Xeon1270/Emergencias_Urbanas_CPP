# Emergencias Urbanas — C++

Proyecto de **Estructuras Computacionales Avanzadas**: una ciudad simulada modelada como grafo para analizar conectividad, rutas de traslado, infraestructura y asignaciones de recursos ante emergencias.

## Integrantes

- De Luna Santos José Emiliano
- Lomelí Rodríguez Diego
- Sandoval Velasco Noé

**Profesor:** Miguel Ángel Meza de Luna  
**Institución:** Universidad Autónoma de Aguascalientes  
**Periodo:** agosto-diciembre de 2026

## Algoritmos

| Archivo | Función |
|---|---|
| `src/algoritmos/bfs.cpp` | Recorrido en anchura y componentes |
| `src/algoritmos/dfs.cpp` | Recorrido en profundidad |
| `src/algoritmos/bipartito.cpp` | Coloreo y detección de grafo bipartito |
| `src/algoritmos/arbol.cpp` | Conectividad, ciclos y verificación de árbol |
| `src/algoritmos/dijkstra.cpp` | Camino con menor tiempo |
| `src/algoritmos/kruskal.cpp` | Bosque o árbol de expansión mínima según conectividad |
| `src/algoritmos/pareo.cpp` | Pareo máximo de Edmonds con *blossoms* |

Los algoritmos usan C++17 estándar; la interfaz gráfica utiliza Qt6 Widgets.

## Datos y funcionamiento

La ciudad incluye 20 ubicaciones, 31 calles bidireccionales, 6 unidades y 5 incidentes simulados. Se conserva el tiempo de traslado y el costo de cada calle por separado.

La aplicación permite ejecutar los algoritmos, consultar vecinos, bloquear y reabrir calles, modificar tiempos, seleccionar la unidad de respuesta más rápida y conectar un sector inicialmente aislado. El pareo máximo asigna unidades a incidentes compatibles y accesibles; **maximiza la cantidad de asignaciones, no minimiza el tiempo total**.

Los datos se cargan desde `src/datos.cpp`. La carpeta `data/` contiene copias CSV de referencia académica: **no son leídas por la aplicación**.

## Ejecutar en Linux (desarrollo)

Requisitos: compilador C++17, CMake, Qt6 Widgets y un generador de compilación como Ninja.

En KDE Neon / Ubuntu:

```bash
sudo apt install build-essential cmake ninja-build qt6-base-dev
cmake -S . -B build -G Ninja
cmake --build build
./build/EmergenciasUrbanas
```

## Ejecutar en Windows (sin compilar)

1. Abrir la pestaña **Actions** de este repositorio.
2. Abrir la ejecución exitosa **Compilar para Windows**.
3. Descargar el artefacto **EmergenciasUrbanas-Windows-x64** (GitHub puede requerir iniciar sesión y los artefactos expiran).
4. Extraer todo el ZIP y ejecutar `EmergenciasUrbanas.exe`.
5. Conservar todas las bibliotecas DLL y la carpeta `platforms` junto al ejecutable. Algunos equipos pueden necesitar el componente Microsoft Visual C++ Redistributable.

**Para desarrollar en Windows:** se requieren CMake, compilador compatible con Qt6 y Qt6 Widgets; el archivo `CMakeLists.txt` define los componentes a compilar.

## Ejemplos rápidos

- **BFS/DFS:** desde el estado inicial, se detectan dos sectores: 0-17 y 18-19.
- **Dijkstra:** de 0 a 17, tiempo mínimo 12 minutos por la ruta 0-7-15-17.
- **Sin ruta:** de 0 a 19, Dijkstra indica que no existe camino.
- **Cambios:** al bloquear 0-7, la ruta de 0 a 7 pasa de 3 a 7 minutos.
- **Pareo máximo:** inicialmente se cubren 4 de 5 incidentes; tras añadir la conexión 17-18 se cubren 5 de 5.

## Estructura

```text
src/                 Código fuente, datos internos e interfaz
src/algoritmos/      Un archivo C++ por algoritmo
data/                Copia de referencia de la ciudad en CSV
tests/               Casos de prueba manuales y resultados esperados
docs/                Informe técnico PDF y evidencias de Windows
.github/workflows/   Compilación automática del ejecutable Windows
CMakeLists.txt        Configuración de compilación
```

## Pruebas y documentación

Se ejecutaron **34 comprobaciones directas del núcleo C++**, con **34 resultados aprobados** y **0 fallos**. Adicionalmente, se registraron once evidencias de ejecución en Windows. La verificación se realiza sin CTest.

Para compilar y ejecutar las pruebas del núcleo con `g++`, desde la raíz del repositorio:

```bash
g++ -std=c++17 -O2 -Isrc -Isrc/algoritmos tests/pruebas_algoritmos.cpp src/datos.cpp src/algoritmos/*.cpp -o pruebas_algoritmos
./pruebas_algoritmos
```

- [Casos de prueba y resultados](tests/CASOS_DE_PRUEBA.md)
- [Registro de las 34 comprobaciones](tests/RESULTADOS_PRUEBAS.txt)
- [Informe técnico completo](docs/INFORME_PROYECTO.pdf)
- [Evidencias gráficas](docs/evidencias/)

**Nota:** el sistema se desarrolló con fines académicos. Los datos no corresponden a una ciudad real ni deben utilizarse para dirigir servicios de emergencia.
