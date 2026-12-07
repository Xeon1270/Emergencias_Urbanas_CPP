#include "ventana.h"
#include "algoritmos/algoritmos.h"

#include <QComboBox>
#include <QFrame>
#include <QFont>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSpinBox>
#include <QString>
#include <QVBoxLayout>

#include <algorithm>
#include <limits>
#include <utility>
#include <sstream>

using namespace std;

Ventana::Ventana(QWidget* parent) : QWidget(parent), datos(cargarDatos()),
                                    datosOriginales(datos) {
    setWindowTitle("Emergencias Urbanas - Algoritmos de Grafos");
    resize(1100, 730);
    setMinimumSize(820, 600);
    setStyleSheet(R"(
        QWidget { background: #F7F5F1; color: #30332F; font-family: Arial; font-size: 13px; }
        QLabel#titulo { font-size: 26px; font-weight: bold; color: #A65947; }
        QLabel#estado { color: #59625C; font-size: 12px; }
        QGroupBox { border: 1px solid #D8D9D3; border-radius: 9px; margin-top: 12px; padding: 12px 8px 8px 8px; font-weight: bold; }
        QGroupBox::title { subcontrol-origin: margin; left: 11px; padding: 0 5px; }
        QPushButton { background: #FFFFFF; border: 1px solid #C9CCC6; border-radius: 6px; padding: 9px 7px; }
        QPushButton:hover { background: #EFE4DC; border: 1px solid #B76B56; }
        QPushButton:pressed { background: #DCCAC0; }
        QComboBox, QSpinBox { background: #FFFFFF; border: 1px solid #C9CCC6; border-radius: 5px; padding: 6px; }
        QPlainTextEdit { background: #FFFFFF; border: 1px solid #D8D9D3; border-radius: 7px; padding: 10px; }
    )");

    auto* principal = new QVBoxLayout(this);
    principal->setContentsMargins(20, 16, 20, 18);
    principal->setSpacing(9);

    auto* titulo = new QLabel("Sistema de Emergencias Urbanas");
    titulo->setObjectName("titulo");
    principal->addWidget(titulo);

    estado = new QLabel;
    estado->setObjectName("estado");
    principal->addWidget(estado);

    auto* columnas = new QHBoxLayout;
    columnas->setSpacing(16);
    principal->addLayout(columnas, 1);

    auto* panelIzquierdo = new QWidget;
    panelIzquierdo->setMinimumWidth(360);
    panelIzquierdo->setMaximumWidth(420);
    auto* controles = new QVBoxLayout(panelIzquierdo);
    controles->setContentsMargins(0, 0, 0, 0);
    controles->setSpacing(8);

    auto* ubicaciones = new QGroupBox("Ubicaciones y tiempos");
    auto* ubicacionesLayout = new QGridLayout(ubicaciones);

    origen = new QComboBox;
    destino = new QComboBox;
    for (int i = 0; i < static_cast<int>(datos.ciudad.nombres.size()); i++) {
        QString nombre = QString::number(i) + " - " + QString::fromStdString(datos.ciudad.nombres[i]);
        origen->addItem(nombre);
        destino->addItem(nombre);
    }
    origen->setCurrentIndex(0);
    destino->setCurrentIndex(17);

    tiempo = new QSpinBox;
    tiempo->setRange(1, 9999);
    tiempo->setValue(5);
    tiempo->setSuffix(" min");

    ubicacionesLayout->addWidget(new QLabel("Origen"), 0, 0);
    ubicacionesLayout->addWidget(origen, 0, 1);
    ubicacionesLayout->addWidget(new QLabel("Destino"), 1, 0);
    ubicacionesLayout->addWidget(destino, 1, 1);
    ubicacionesLayout->addWidget(new QLabel("Tiempo"), 2, 0);
    ubicacionesLayout->addWidget(tiempo, 2, 1);
    controles->addWidget(ubicaciones);

    auto* grupoAlgoritmos = new QGroupBox("Algoritmos de grafos");
    auto* botones = new QGridLayout(grupoAlgoritmos);
    auto agregarBoton = [&](const QString& texto, int fila, int columna, auto funcion) {
        auto* boton = new QPushButton(texto);
        botones->addWidget(boton, fila, columna);
        connect(boton, &QPushButton::clicked, this, funcion);
    };

    agregarBoton("BFS", 0, 0, [this]() { mostrarRecorrido(false); });
    agregarBoton("DFS", 0, 1, [this]() { mostrarRecorrido(true); });
    agregarBoton("Bipartito", 1, 0, [this]() { mostrarBipartito(); });
    agregarBoton("¿Es árbol?", 1, 1, [this]() { mostrarArbol(); });
    agregarBoton("Dijkstra", 2, 0, [this]() { mostrarDijkstra(); });
    agregarBoton("Kruskal", 2, 1, [this]() { mostrarKruskal(); });
    agregarBoton("Pareo máximo", 3, 0, [this]() { mostrarPareo(); });
    agregarBoton("Ver conexiones", 3, 1, [this]() { verGrafo(); });
    controles->addWidget(grupoAlgoritmos);

    auto* grupoEmergencias = new QGroupBox("Atención de emergencias");
    auto* emergenciasLayout = new QVBoxLayout(grupoEmergencias);
    incidente = new QComboBox;
    for (const auto& actual : datos.incidentes) {
        incidente->addItem(QString::fromStdString(actual.nombre));
    }
    emergenciasLayout->addWidget(incidente);
    auto* mejorUnidad = new QPushButton("Buscar la unidad más rápida");
    emergenciasLayout->addWidget(mejorUnidad);
    connect(mejorUnidad, &QPushButton::clicked, this, [this]() { mostrarMejorUnidad(); });
    controles->addWidget(grupoEmergencias);

    auto* grupoCalles = new QGroupBox("Modificar la ciudad");
    auto* callesLayout = new QGridLayout(grupoCalles);
    auto* cerrar = new QPushButton("Bloquear calle");
    auto* reabrir = new QPushButton("Reabrir calle");
    auto* cambiar = new QPushButton("Cambiar tiempo");
    auto* conectar = new QPushButton("Conectar sector 17 - 18");
    auto* reiniciar = new QPushButton("Restablecer ciudad");
    callesLayout->addWidget(cerrar, 0, 0);
    callesLayout->addWidget(reabrir, 0, 1);
    callesLayout->addWidget(cambiar, 1, 0);
    callesLayout->addWidget(conectar, 1, 1);
    callesLayout->addWidget(reiniciar, 2, 0, 1, 2);
    connect(cerrar, &QPushButton::clicked, this, [this]() { cerrarCalle(); });
    connect(reabrir, &QPushButton::clicked, this, [this]() { reabrirCalle(); });
    connect(cambiar, &QPushButton::clicked, this, [this]() { modificarTiempo(); });
    connect(conectar, &QPushButton::clicked, this, [this]() { conectarSector(); });
    connect(reiniciar, &QPushButton::clicked, this, [this]() { restablecerCiudad(); });
    controles->addWidget(grupoCalles);
    controles->addStretch();

    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidget(panelIzquierdo);
    columnas->addWidget(scroll, 2);

    auto* panelResultados = new QVBoxLayout;
    panelResultados->addWidget(new QLabel("Resultados de la simulación"));
    salida = new QPlainTextEdit;
    salida->setReadOnly(true);
    salida->setFont(QFont("Monospace", 10));
    panelResultados->addWidget(salida, 1);
    columnas->addLayout(panelResultados, 3);

    actualizarEstado();
    salida->setPlainText(
        "Ciudad simulada cargada.\n\n"
        "Seleccione un algoritmo para consultar sus resultados.\n"
        "Dijkstra usa tiempos de traslado y Kruskal usa costos de instalación.\n\n"
        "Prueba sugerida:\n"
        "1. Calcula Dijkstra entre 0 y 17.\n"
        "2. Consulta el pareo máximo.\n"
        "3. Conecta el sector 17 - 18.\n"
        "4. Consulta el pareo máximo nuevamente."
    );
}

void Ventana::actualizarEstado() {
    int conexiones = static_cast<int>(datos.ciudad.tiempos.size());
    int sectores = static_cast<int>(bfs(datos.ciudad.grafo).size());
    estado->setText(QString("%1 ubicaciones  |  %2 calles  |  %3 sectores  |  %4 unidades  |  %5 incidentes simulados")
        .arg(static_cast<int>(datos.ciudad.nombres.size())).arg(conexiones).arg(sectores)
        .arg(static_cast<int>(datos.unidades.size())).arg(static_cast<int>(datos.incidentes.size())));
}

void Ventana::mostrarRecorrido(bool profundidad) {
    auto componentes = profundidad ? dfs(datos.ciudad.grafo) : bfs(datos.ciudad.grafo);
    QString texto = profundidad ? "DFS - Recorrido en profundidad\n" : "BFS - Recorrido en anchura\n";
    texto += "\nComponentes conectadas: " + QString::number(static_cast<int>(componentes.size())) + "\n";
    for (int i = 0; i < static_cast<int>(componentes.size()); i++) {
        texto += "\nComponente " + QString::number(i + 1) + ":\n";
        for (int nodo : componentes[i]) {
            texto += "  " + QString::number(nodo) + " - " +
                QString::fromStdString(datos.ciudad.nombres[nodo]) + "\n";
        }
    }
    salida->setPlainText(texto);
}

void Ventana::mostrarBipartito() {
    auto resultado = bipartito(datos.ciudad.grafo);
    QString texto = "BIPARTITO - Coloreo con dos colores\n\n";
    if (!resultado.esBipartito) {
        texto += "La red vial NO es bipartita.\n"
                 "Existe al menos un ciclo impar, por lo que no puede colorearse con dos colores.\n";
    } else {
        texto += "La red vial ES bipartita.\n";
        texto += QString("Grupo A: %1 vertices\nGrupo B: %2 vertices\n")
            .arg(static_cast<int>(resultado.grupoA.size())).arg(static_cast<int>(resultado.grupoB.size()));
        texto += resultado.esCompleto ? "Es bipartita completa.\n" : "No es bipartita completa.\n";
    }
    salida->setPlainText(texto);
}

void Ventana::mostrarArbol() {
    auto resultado = verificarArbol(datos.ciudad.grafo);
    QString texto = "VERIFICACIÓN DE ÁRBOL\n\n";
    texto += QString("¿Está conectado? %1\n").arg(resultado.conectado ? "Sí" : "No");
    texto += QString("¿Tiene ciclos? %1\n").arg(resultado.tieneCiclos ? "Sí" : "No");
    texto += QString("Aristas: %1\n").arg(resultado.aristas);
    texto += QString("¿Tiene n - 1 aristas? %1\n").arg(resultado.cumpleNMenosUno ? "Sí" : "No");
    texto += resultado.esArbol ? "\nES un árbol.\n" : "\nNO es un árbol.\n";
    salida->setPlainText(texto);
}

void Ventana::mostrarDijkstra() {
    int a = origen->currentIndex();
    int b = destino->currentIndex();
    auto resultado = dijkstra(datos.ciudad.grafo, datos.ciudad.tiempos, a, b);
    QString texto = "DIJKSTRA - Ruta de menor tiempo\n\n";
    texto += "Origen: " + QString::fromStdString(datos.ciudad.nombres[a]) + "\n";
    texto += "Destino: " + QString::fromStdString(datos.ciudad.nombres[b]) + "\n";
    if (resultado.second.empty()) {
        texto += "\nNO existe una ruta entre estas ubicaciones.\n";
    } else {
        texto += "\nTiempo mínimo: " + QString::number(resultado.first) + " minutos\n\nRuta:\n";
        for (int nodo : resultado.second) {
            texto += "  " + QString::number(nodo) + " - " +
                QString::fromStdString(datos.ciudad.nombres[nodo]) + "\n";
        }
    }
    salida->setPlainText(texto);
}

void Ventana::mostrarKruskal() {
    auto resultado = kruskal(datos.ciudad.grafo, datos.ciudad.costos);
    QString texto = "KRUSKAL - Conexiones de costo mínimo\n\n";
    texto += "Costo total: " + QString::number(resultado.costoTotal) + " miles de pesos\n";
    texto += "Componentes: " + QString::number(resultado.componentes) + "\n";
    if (resultado.componentes > 1) {
        texto += "\nLa ciudad está desconectada: se obtiene un bosque mínimo.\n";
    } else {
        texto += "\nSe obtiene un árbol de expansión mínima.\n";
    }
    texto += "\nConexiones elegidas:\n";
    for (auto [a, b, costo] : resultado.aristas) {
        texto += QString("  %1 - %2 : %3 mil pesos\n").arg(a).arg(b).arg(costo);
    }
    salida->setPlainText(texto);
}

void Ventana::verGrafo() {
    QString texto = "LISTA DE ADYACENCIA - Red de la ciudad\n\n";
    for (int i = 0; i < static_cast<int>(datos.ciudad.grafo.size()); i++) {
        texto += QString::number(i) + " - " +
            QString::fromStdString(datos.ciudad.nombres[i]) + "\n";
        for (int vecino : datos.ciudad.grafo[i]) {
            int a = min(i, vecino), b = max(i, vecino);
            int minutos = datos.ciudad.tiempos.at({a, b});
            texto += "    -> " + QString::number(vecino) + " (" +
                QString::number(minutos) + " min)\n";
        }
        if (datos.ciudad.grafo[i].empty()) {
            texto += "    Sin calles disponibles\n";
        }
        texto += "\n";
    }
    salida->setPlainText(texto);
}

void Ventana::mostrarPareo() {
    int unidades = static_cast<int>(datos.unidades.size());
    int incidentes = static_cast<int>(datos.incidentes.size());
    Grafo compatibilidad(unidades + incidentes);

    for (int i = 0; i < unidades; i++) {
        const auto& unidad = datos.unidades[i];
        if (!unidad.disponible) {
            continue;
        }
        for (int j = 0; j < incidentes; j++) {
            const auto& evento = datos.incidentes[j];
            if (unidad.tipo != evento.tipo) {
                continue;
            }
            auto ruta = dijkstra(datos.ciudad.grafo, datos.ciudad.tiempos,
                                 unidad.ubicacion, evento.ubicacion);
            if (!ruta.second.empty()) {
                compatibilidad[i].push_back(unidades + j);
                compatibilidad[unidades + j].push_back(i);
            }
        }
    }

    vector<int> pareja = pareoMaximo(compatibilidad);
    int asignados = 0;
    QString texto = "EDMONDS - Pareo máximo de recursos\n\n";
    texto += "Se forma un grafo de unidades e incidentes compatibles.\n";
    texto += "Una unidad solo puede atender un incidente.\n\n";

    for (int j = 0; j < incidentes; j++) {
        const auto& evento = datos.incidentes[j];
        texto += QString("Incidente %1: %2\n").arg(j + 1)
            .arg(QString::fromStdString(evento.nombre));
        int unidad = pareja[unidades + j];
        if (unidad == -1) {
            texto += "  SIN ASIGNACIÓN (no hay unidad compatible y alcanzable)\n\n";
        } else {
            auto ruta = dijkstra(datos.ciudad.grafo, datos.ciudad.tiempos,
                                 datos.unidades[unidad].ubicacion, evento.ubicacion);
            texto += "  Unidad: " + QString::fromStdString(datos.unidades[unidad].nombre) + "\n";
            texto += "  Traslado: " + QString::number(ruta.first) + " minutos\n\n";
            asignados++;
        }
    }
    texto += QString("Asignaciones máximas: %1 de %2\n").arg(asignados).arg(incidentes);
    texto += "\nEste pareo maximiza la cantidad de incidentes cubiertos, no el tiempo total.\n";
    salida->setPlainText(texto);
}

void Ventana::mostrarMejorUnidad() {
    int j = incidente->currentIndex();
    const auto& evento = datos.incidentes[j];
    int elegida = -1;
    int mejorTiempo = numeric_limits<int>::max();
    vector<int> mejorRuta;

    for (int i = 0; i < static_cast<int>(datos.unidades.size()); i++) {
        const auto& unidad = datos.unidades[i];
        if (!unidad.disponible || unidad.tipo != evento.tipo) {
            continue;
        }
        auto ruta = dijkstra(datos.ciudad.grafo, datos.ciudad.tiempos,
                             unidad.ubicacion, evento.ubicacion);
        if (!ruta.second.empty() && ruta.first < mejorTiempo) {
            elegida = i;
            mejorTiempo = ruta.first;
            mejorRuta = ruta.second;
        }
    }

    QString texto = "SELECCIÓN DE UNIDAD CON DIJKSTRA\n\n";
    texto += "Incidente: " + QString::fromStdString(evento.nombre) + "\n";
    texto += "Tipo: " + QString::fromStdString(evento.tipo) + "\n\n";
    if (elegida == -1) {
        texto += "No existe una unidad compatible que pueda llegar al incidente.\n";
    } else {
        texto += "Unidad recomendada: " + QString::fromStdString(datos.unidades[elegida].nombre) + "\n";
        texto += "Tiempo: " + QString::number(mejorTiempo) + " minutos\n\nRuta:\n";
        for (int nodo : mejorRuta) {
            texto += "  " + QString::number(nodo) + " - " +
                QString::fromStdString(datos.ciudad.nombres[nodo]) + "\n";
        }
    }
    salida->setPlainText(texto);
}

void Ventana::cerrarCalle() {
    int a = origen->currentIndex(), b = destino->currentIndex();
    bool hecho = bloquearCalle(datos.ciudad, a, b);
    actualizarEstado();
    salida->setPlainText(hecho ? "Calle bloqueada. Ejecute Dijkstra para ver la nueva ruta."
                                : "No existe una calle directa entre las ubicaciones elegidas.");
}

void Ventana::reabrirCalle() {
    int a = origen->currentIndex(), b = destino->currentIndex();
    auto clave = make_pair(min(a, b), max(a, b));
    if (!datosOriginales.ciudad.tiempos.count(clave)) {
        salida->setPlainText("Esta calle no existe en la ciudad original.");
        return;
    }
    bool hecho = agregarCalle(datos.ciudad, a, b,
                              datosOriginales.ciudad.tiempos.at(clave),
                              datosOriginales.ciudad.costos.at(clave));
    actualizarEstado();
    salida->setPlainText(hecho ? "Calle reabierta con sus tiempos y costos originales."
                                : "Esta calle ya se encuentra abierta.");
}

void Ventana::modificarTiempo() {
    int a = origen->currentIndex(), b = destino->currentIndex();
    bool hecho = cambiarTiempo(datos.ciudad, a, b, tiempo->value());
    salida->setPlainText(hecho ? "Tiempo actualizado. Vuelva a ejecutar Dijkstra para comparar."
                                : "No existe una calle directa entre las ubicaciones elegidas.");
}

void Ventana::conectarSector() {
    bool hecho = agregarCalle(datos.ciudad, 17, 18, 5, 100);
    actualizarEstado();
    salida->setPlainText(hecho ? "Se agregó la conexión 17 - 18 (5 min, 100 mil pesos).\n"
                                 "Ahora puede recalcular rutas, Kruskal y pareos."
                                : "La conexión 17 - 18 ya existe.");
}

void Ventana::restablecerCiudad() {
    datos = datosOriginales;
    actualizarEstado();
    salida->setPlainText("Ciudad restablecida a sus datos originales.");
}
