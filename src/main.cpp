#include "interfaz/ventana.h"

#include <QApplication>

using namespace std;

int main(int argc, char* argv[]) {
    QApplication aplicacion(argc, argv);
    Ventana ventana;
    ventana.show();
    return aplicacion.exec();
}
