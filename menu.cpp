#include "menu.h"

#include <iostream>

#include "compras.h"
#include "datos.h"
#include "finanzas.h"
#include "inventario.h"
#include "productos.h"
#include "reportes.h"
#include "validaciones.h"
#include "ventas.h"

using namespace std;

int elegirOpcion(const string& titulo, const vector<string>& opciones, const string& textoCero) {
    cout << "\n=== " << titulo << " ===\n";
    for (size_t i = 0; i < opciones.size(); i++) {
        cout << "  " << i + 1 << ". " << opciones[i] << "\n";
    }
    cout << "  0. " << textoCero << "\n";
    return leerEntero("Opcion: ", 0, static_cast<int>(opciones.size()));
}

void mostrarBienvenida() {
    cout << "==============================================\n"
         << "   CUMBRES BORRASCOSAS - El libro mayor de Heathcliff\n"
         << " Sistema de gestion empresarial en consola cortesia de un loco\n"
         << "==============================================\n"
         << "«La venganza no puede esperar. Las cuentas pendientes, talvez.»\n"
         << "Aviso: los datos solo existen en memoria y se pierden al salir.\n\n";
}

void ejecutarMenuPrincipal(Sistema& sistema) {
    while (true) {
        int opcion = elegirOpcion("MENU PRINCIPAL",
                                  {"Productos", "Inventario", "Compras y proveedores", "Ventas y clientes",
                                   "Finanzas (caja)", "Reportes", "Administracion"},
                                  "Salir");
        switch (opcion) {
            case 1: menuProductos(sistema); break;
            case 2: menuInventario(sistema); break;
            case 3: menuCompras(sistema); break;
            case 4: menuVentas(sistema); break;
            case 5: menuFinanzas(sistema); break;
            case 6: menuReportes(sistema); break;
            case 7: menuAdministracion(sistema); break;
            case 0:
                if (confirmar("Seguro que desea salir? Se perderan todos los datos")) {
                    cout << "Hasta luego, señor Heathcliff, que tenga buen dia.\n";
                    return;
                }
                break;
        }
    }
}

void menuAdministracion(Sistema& sistema) {
    while (true) {
        int opcion = elegirOpcion("ADMINISTRACION", {"Cambiar umbral de bajo inventario",
                                                     "Cargar datos de demostracion", "Ver configuracion"});
        switch (opcion) {
            case 0: return;
            case 1:
                cout << "Umbral actual: " << sistema.umbralBajoInventario << " unidades.\n";
                sistema.umbralBajoInventario = leerEntero("Nuevo umbral (1-10000): ", 1, 10000);
                cout << "  Umbral actualizado a " << sistema.umbralBajoInventario << ".\n";
                break;
            case 2:
                if (!sistema.productos.empty() || !sistema.proveedores.empty() || !sistema.clientes.empty()) {
                    cout << "  Solo se pueden cargar los datos de demostracion con el sistema vacio.\n";
                } else {
                    cargarDatosDemo(sistema);
                }
                break;
            case 3:
                cout << "  Caja inicial (herencia): $" << sistema.cajaInicial << "\n"
                     << "  Umbral de bajo inventario: " << sistema.umbralBajoInventario << " unidades\n";
                break;
        }
    }
}
