// Punto de entrada Ãºnico del programa.
#include <iomanip>
#include <iostream>

#include "datos.h"
#include "menu.h"
#include "modelos.h"
#include "validaciones.h"

using namespace std;

int main() {
    cout << fixed << setprecision(2);  // todos los importes con 2 decimales
    Sistema sistema;
    mostrarBienvenida();
    if (confirmar(" ¿Desea cargar los datos de demostracion?")) cargarDatosDemo(sistema);
    ejecutarMenuPrincipal(sistema);
    return 0;
}
