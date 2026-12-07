#ifndef DATOS_H
#define DATOS_H

#include <map>
#include <string>
#include <utility>
#include <vector>

using Grafo = std::vector<std::vector<int>>;
using Pesos = std::map<std::pair<int, int>, int>;

struct Ciudad {
    std::vector<std::string> nombres;
    Grafo grafo;
    Pesos tiempos;
    Pesos costos;
};

struct Unidad {
    std::string nombre;
    int ubicacion;
    std::string tipo;
    bool disponible;
};

struct Incidente {
    std::string nombre;
    int ubicacion;
    std::string tipo;
};

struct Datos {
    Ciudad ciudad;
    std::vector<Unidad> unidades;
    std::vector<Incidente> incidentes;
};

Datos cargarDatos();
bool existeCalle(const Ciudad& ciudad, int a, int b);
bool agregarCalle(Ciudad& ciudad, int a, int b, int tiempo, int costo);
bool bloquearCalle(Ciudad& ciudad, int a, int b);
bool cambiarTiempo(Ciudad& ciudad, int a, int b, int tiempo);

#endif
