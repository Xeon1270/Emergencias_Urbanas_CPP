cmake_minimum_required(VERSION 3.16)
project(EmergenciasUrbanas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(EmergenciasUrbanas
    src/main.cpp
    src/datos.cpp
    src/algoritmos/bfs.cpp
    src/algoritmos/dfs.cpp
    src/algoritmos/bipartito.cpp
    src/algoritmos/arbol.cpp
    src/algoritmos/dijkstra.cpp
    src/algoritmos/kruskal.cpp
    src/algoritmos/pareo.cpp
    src/interfaz/ventana.cpp
)

target_include_directories(EmergenciasUrbanas PRIVATE src src/algoritmos src/interfaz)
target_link_libraries(EmergenciasUrbanas PRIVATE Qt6::Widgets)
