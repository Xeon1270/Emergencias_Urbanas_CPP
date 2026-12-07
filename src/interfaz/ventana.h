#ifndef VENTANA_H
#define VENTANA_H

#include "datos.h"

#include <QWidget>

class QComboBox;
class QLabel;
class QPlainTextEdit;
class QSpinBox;

class Ventana : public QWidget {
public:
    explicit Ventana(QWidget* parent = nullptr);

private:
    Datos datos;
    Datos datosOriginales;
    QComboBox* origen;
    QComboBox* destino;
    QComboBox* incidente;
    QSpinBox* tiempo;
    QPlainTextEdit* salida;
    QLabel* estado;

    void actualizarEstado();
    void mostrarRecorrido(bool profundidad);
    void mostrarBipartito();
    void mostrarArbol();
    void mostrarDijkstra();
    void mostrarKruskal();
    void verGrafo();
    void mostrarPareo();
    void mostrarMejorUnidad();
    void cerrarCalle();
    void reabrirCalle();
    void modificarTiempo();
    void conectarSector();
    void restablecerCiudad();
};

#endif
