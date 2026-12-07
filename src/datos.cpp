#include "datos.h"

#include <algorithm>
#include <tuple>

using namespace std;

bool existeCalle(const Ciudad& ciudad, int a, int b) {
    if (a < 0 || b < 0 || a >= static_cast<int>(ciudad.grafo.size()) ||
        b >= static_cast<int>(ciudad.grafo.size()) || a == b) {
        return false;
    }
    return ciudad.tiempos.count({min(a, b), max(a, b)}) > 0;
}

bool agregarCalle(Ciudad& ciudad, int a, int b, int tiempo, int costo) {
    int n = static_cast<int>(ciudad.grafo.size());
    if (a < 0 || b < 0 || a >= n || b >= n || a == b || tiempo <= 0 ||
        costo <= 0 || existeCalle(ciudad, a, b)) {
        return false;
    }

    ciudad.grafo[a].push_back(b);
    ciudad.grafo[b].push_back(a);
    sort(ciudad.grafo[a].begin(), ciudad.grafo[a].end());
    sort(ciudad.grafo[b].begin(), ciudad.grafo[b].end());
    ciudad.tiempos[{min(a, b), max(a, b)}] = tiempo;
    ciudad.costos[{min(a, b), max(a, b)}] = costo;
    return true;
}

bool bloquearCalle(Ciudad& ciudad, int a, int b) {
    if (!existeCalle(ciudad, a, b)) {
        return false;
    }

    auto& vecinosA = ciudad.grafo[a];
    auto& vecinosB = ciudad.grafo[b];
    vecinosA.erase(remove(vecinosA.begin(), vecinosA.end(), b), vecinosA.end());
    vecinosB.erase(remove(vecinosB.begin(), vecinosB.end(), a), vecinosB.end());
    ciudad.tiempos.erase({min(a, b), max(a, b)});
    ciudad.costos.erase({min(a, b), max(a, b)});
    return true;
}

bool cambiarTiempo(Ciudad& ciudad, int a, int b, int tiempo) {
    if (tiempo <= 0 || !existeCalle(ciudad, a, b)) {
        return false;
    }
    ciudad.tiempos[{min(a, b), max(a, b)}] = tiempo;
    return true;
}

Datos cargarDatos() {
    Datos datos;
    datos.ciudad.nombres = {
        "Estacion Bomberos Centro", "Estacion Bomberos Norte", "Estacion Cruz Roja Sur",
        "Estacion Proteccion Civil", "Hospital General", "Hospital Norte",
        "Clinica Sur", "Centro Historico", "Col. Jardines", "Col. Industrial",
        "Col. Las Flores", "Col. Del Valle", "Col. San Marcos", "Col. La Loma",
        "Col. Villas", "Parque Poniente", "Col. Nueva", "Col. Alta",
        "Fracc. Aislado A", "Fracc. Aislado B"
    };
    datos.ciudad.grafo.resize(datos.ciudad.nombres.size());

    vector<tuple<int, int, int, int>> calles = {
        {0, 7, 3, 40}, {0, 4, 4, 55}, {0, 8, 5, 60}, {0, 10, 6, 70},
        {7, 4, 3, 35}, {7, 11, 4, 45}, {7, 15, 6, 80}, {1, 7, 7, 90},
        {1, 5, 3, 50}, {1, 9, 4, 65}, {1, 12, 5, 70}, {5, 12, 3, 30},
        {5, 13, 5, 60}, {9, 13, 4, 50}, {9, 12, 6, 85}, {12, 13, 4, 45},
        {2, 6, 3, 45}, {2, 10, 4, 55}, {2, 16, 5, 65}, {6, 16, 4, 40},
        {6, 14, 6, 75}, {10, 14, 5, 60}, {10, 8, 4, 50}, {8, 11, 5, 55},
        {3, 11, 4, 50}, {3, 15, 5, 60}, {3, 17, 4, 45}, {15, 17, 3, 35},
        {11, 16, 7, 95}, {14, 16, 3, 30}, {18, 19, 2, 20}
    };

    for (auto [a, b, tiempo, costo] : calles) {
        agregarCalle(datos.ciudad, a, b, tiempo, costo);
    }

    datos.unidades = {
        {"Ambulancia Cruz Roja Sur", 2, "Medica", true},
        {"Ambulancia Hospital General", 4, "Medica", true},
        {"Ambulancia Hospital Norte", 5, "Medica", true},
        {"Bomberos Centro", 0, "Incendio", true},
        {"Bomberos Norte", 1, "Incendio", true},
        {"Proteccion Civil", 3, "Rescate", true}
    };

    datos.incidentes = {
        {"Accidente en Col. Jardines", 8, "Medica"},
        {"Incendio en Col. San Marcos", 12, "Incendio"},
        {"Rescate en Col. Nueva", 16, "Rescate"},
        {"Emergencia en Fracc. Aislado A", 18, "Medica"},
        {"Incendio en Col. Alta", 17, "Incendio"}
    };
    return datos;
}
