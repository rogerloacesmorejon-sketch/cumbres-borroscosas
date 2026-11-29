 // ventas.cpp - Módulo de ventas y clientes (RF-25 a RF-31)

#include "ventas.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

#include "validaciones.h"
#include "productos.h"
#include "inventario.h"
#include "finanzas.h"
#include "operaciones.h"
#include "menu.h"

using namespace std;

// ============================================================
// BÚSQUEDAS
// ============================================================

// Devuelve la posición del cliente con ese ID, o -1 si no existe.
int buscarIndiceCliente(const Sistema& sistema, int id) {
    int totalClientes = (int)sistema.clientes.size();
    for (int i = 0; i < totalClientes; i++) {
        if (sistema.clientes[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Devuelve la posición de la venta con ese ID, o -1 si no existe.
static int buscarIndiceVenta(const Sistema& sistema, int idVenta) {
    int totalVentas = (int)sistema.ventas.size();
    for (int i = 0; i < totalVentas; i++) {
        if (sistema.ventas[i].id == idVenta) {
            return i;
        }
    }
    return -1;
}

// ============================================================
// CLIENTES
// ============================================================

void registrarCliente(Sistema& sistema) {
    cout << "\n--- REGISTRAR CLIENTE ---\n";

    int idNuevo = leerEntero("ID (1-99999): ", 1, ID_MAXIMO);

    // RF-10: no puede haber dos clientes con el mismo ID
    if (buscarIndiceCliente(sistema, idNuevo) != -1) {
        cout << "Ya existe un cliente con ese ID. No se registró nada.\n";
        return;
    }

    Cliente nuevoCliente;
    nuevoCliente.id = idNuevo;
    nuevoCliente.nombre = leerTexto("Nombre: ");
    nuevoCliente.contacto = leerLinea("Contacto (opcional, Enter para omitir): ");

    sistema.clientes.push_back(nuevoCliente);
    cout << "Cliente \"" << nuevoCliente.nombre << "\" registrado.\n";
}

void listarClientes(const Sistema& sistema) {
    if (sistema.clientes.empty()) {
        cout << "No hay clientes registrados.\n";
        return;
    }

    cout << "\n--- CLIENTES ---\n";
    cout << left << setw(6) << "ID" << setw(30) << "Nombre" << "Contacto\n";
    cout << string(60, '-') << "\n";

    for (int i = 0; i < (int)sistema.clientes.size(); i++) {
        const Cliente& c = sistema.clientes[i];
        cout << left << setw(6) << c.id
             << setw(30) << c.nombre.substr(0, 29);

        if (c.contacto.empty()) {
            cout << "-";
        } else {
            cout << c.contacto;
        }
        cout << "\n";
    }
}

// ============================================================
// VENTAS
// ============================================================

// Pide un cliente al usuario. Devuelve 0 si se vende sin cliente.
static int pedirCliente(const Sistema& sistema) {
    if (sistema.clientes.empty()) {
        cout << "No hay clientes registrados: la venta sera sin cliente.\n";
        return 0;
    }

    while (true) {
        int id = leerEntero("ID del cliente (0 = sin cliente): ", 0, ID_MAXIMO);
        if (id == 0) {
            return 0;
        }
        if (buscarIndiceCliente(sistema, id) != -1) {
            return id;
        }
        cout << "Ese cliente no existe. Intente de nuevo.\n";
    }
}

void registrarVenta(Sistema& sistema) {
    if (sistema.productos.empty()) {
        cout << "No hay productos en el catalogo.\n";
        return;
    }

    cout << "\n--- REGISTRAR VENTA ---\n";
    // 1) Elegir cliente
    int idCliente = pedirCliente(sistema);
    string nombreCliente;
    if (idCliente == 0) {
        nombreCliente = "Sin cliente";
    } else {
        int pos = buscarIndiceCliente(sistema, idCliente);
        nombreCliente = sistema.clientes[pos].nombre;
    }

    // 2) Ir añadiendo productos a la venta
    vector<LineaOperacion> lineas;

    while (true) {
        int idProducto = leerEntero("\nID del producto (0 para terminar): ", 0, ID_MAXIMO);
        if (idProducto == 0) {
            break;
        }

        int posProducto = buscarIndiceProducto(sistema, idProducto);
        if (posProducto == -1) {
            cout << "Ese producto no existe.\n";
            continue;
        }

        const Producto& productoActual = sistema.productos[posProducto];

        // Lo ya añadido a esta misma venta también descuenta stock
        int yaEnVenta = cantidadEnLineas(lineas, productoActual.id);
        int disponible = productoActual.cantidad - yaEnVenta;

        if (disponible <= 0) {
            cout << "No quedan existencias de " << productoActual.nombre << ".\n";
            continue;
        }

        cout << "Quedan " << disponible << " unidades de " << productoActual.nombre << ".\n";
        int cantidad = leerEntero("Cantidad a vender: ", 1, CANTIDAD_MAXIMA);

        // RF-27: no se puede vender más de lo disponible
        if (cantidad > disponible) {
            cout << "Solo hay " << disponible << " disponibles.\n";
            continue;
        }

        agregarLinea(lineas, productoActual, cantidad, productoActual.precioVenta);
        cout << "Añadido. Subtotal: $" << calcularTotalLineas(lineas) << "\n";
    }

    if (lineas.empty()) {
        cout << "Venta cancelada: no se añadió ningún producto.\n";
        return;
    }

    double totalVenta = calcularTotalLineas(lineas);

    // 3) RF-29: mostrar resumen antes de confirmar
    cout << "\n--- RESUMEN ---\n";
    cout << "Cliente: " << nombreCliente << "\n";
    imprimirLineas(lineas);

    if (!confirmar("Confirmar la venta?")) {
        cout << "Venta cancelada.\n";
        return;
    }

    // 4) Crear la venta
    int idNuevaVenta = sistema.siguienteVentaId;
    sistema.siguienteVentaId++;

    Venta venta;
    venta.id = idNuevaVenta;
    venta.clienteId = idCliente;
    venta.nombreCliente = nombreCliente;
    venta.lineas = lineas;
    venta.total = totalVenta;
    venta.anulada = false;

    // 5) Descontar stock y anotar movimiento (RF-28)
    for (int i = 0; i < (int)lineas.size(); i++) {
        int posP = buscarIndiceProducto(sistema, lineas[i].productoId);
        sistema.productos[posP].cantidad -= lineas[i].cantidad;
        registrarMovimiento(sistema, sistema.productos[posP], lineas[i].cantidad,
                            "SALIDA", "Venta #" + to_string(idNuevaVenta));
    }

    // 6) Registrar ingreso en caja
    registrarMovimientoCaja(sistema, "INGRESO",
                            "Venta #" + to_string(idNuevaVenta) + " a " + nombreCliente,
                            "Ventas", totalVenta);

    // 7) Guardar la venta
    sistema.ventas.push_back(venta);

    cout << "Venta #" << idNuevaVenta << " registrada por $" << totalVenta << ".\n";
    cout << "Caja disponible: $" << cajaActual(sistema) << "\n";
}

void listarVentas(const Sistema& sistema) {
    if (sistema.ventas.empty()) {
        cout << "No hay ventas registradas.\n";
        return;
    }

    cout << "\n--- VENTAS ---\n";
    cout << left << setw(6) << "#"
         << setw(26) << "Cliente"
         << right << setw(12) << "Productos"
         << setw(14) << "Total" << "   Estado\n";
    cout << string(70, '-') << "\n";

    for (int i = 0; i < (int)sistema.ventas.size(); i++) {
        const Venta& v = sistema.ventas[i];
        cout << left << setw(6) << v.id
             << setw(26) << v.nombreCliente.substr(0, 25)
             << right << setw(12) << v.lineas.size()
             << setw(14) << v.total << "   ";
              if (v.anulada) {
            cout << "ANULADA\n";
        } else {
            cout << "Valida\n";
        }
    }
}

void detalleVenta(const Sistema& sistema) {
    if (sistema.ventas.empty()) {
        cout << "No hay ventas registradas.\n";
        return;
    }

    int idBuscar = leerEntero("Numero de venta: ", 1, ID_MAXIMO);
    int pos = buscarIndiceVenta(sistema, idBuscar);

    if (pos == -1) {
        cout << "Esa venta no existe.\n";
        return;
    }

    const Venta& v = sistema.ventas[pos];
    cout << "\nVenta #" << v.id << " - Cliente: " << v.nombreCliente;
    if (v.anulada) {
        cout << "  [ANULADA]";
    }
    cout << "\n";
    imprimirLineas(v.lineas);
}

void anularVenta(Sistema& sistema) {
    if (sistema.ventas.empty()) {
        cout << "No hay ventas registradas.\n";
        return;
    }

    int idBuscar = leerEntero("Número de venta a anular: ", 1, ID_MAXIMO);
    int pos = buscarIndiceVenta(sistema, idBuscar);

    if (pos == -1) {
        cout << "Esa venta no existe.\n";
        return;
    }

    Venta& venta = sistema.ventas[pos];

    // Regla 1: no anular dos veces
    if (venta.anulada) {
        cout << "La venta #" << venta.id << " ya está anulada.\n";
        return;
    }

    // Regla 2: todos los productos deben seguir existiendo
    for (int i = 0; i < (int)venta.lineas.size(); i++) {
        if (buscarIndiceProducto(sistema, venta.lineas[i].productoId) == -1) {
            cout << "No se puede anular: el producto \""
                 << venta.lineas[i].nombreProducto << "\" ya no existe.\n";
            return;
        }
    }

    // Regla 3: debe haber dinero para el reembolso (RF-36)
    double cajaDisponible = cajaActual(sistema);
    if (venta.total > cajaDisponible) {
        cout << "No se puede anular: el reembolso es de $" << venta.total
             << " y la caja tiene $" << cajaDisponible << ".\n";
        return;
    }

    cout << "\nVenta #" << venta.id << " - Cliente: " << venta.nombreCliente << "\n";
    imprimirLineas(venta.lineas);

    if (!confirmar("Anular esta venta? Se devolvera el stock y se reembolsara el importe")) {
        cout << "Anulacion cancelada.\n";
        return;
    }

    // Devolver stock
    for (int i = 0; i < (int)venta.lineas.size(); i++) {
        int posP = buscarIndiceProducto(sistema, venta.lineas[i].productoId);
        sistema.productos[posP].cantidad += venta.lineas[i].cantidad;
        registrarMovimiento(sistema, sistema.productos[posP], venta.lineas[i].cantidad,
                            "ENTRADA", "Anulacion venta #" + to_string(venta.id));
    }

    // Registrar reembolso como gasto
    registrarMovimientoCaja(sistema, "GASTO",
                            "Reembolso anulacion venta #" + to_string(venta.id),
                            "Anulaciones", venta.total);

    venta.anulada = true;

    cout << "Venta #" << venta.id << " anulada. Stock restaurado.\n";
    cout << "Caja disponible: $" << cajaActual(sistema) << "\n";
}

// ============================================================
// MENÚ
// ============================================================

void menuVentas(Sistema& sistema) {
    bool salir = false;

    while (!salir) {
        int opcion = elegirOpcion("VENTAS Y CLIENTES", {
            "Registrar cliente",
            "Listar clientes",
            "Registrar venta",
            "Listar ventas",
            "Detalle de una venta",
            "Anular venta"
        });

        if (opcion == 0) {
            salir = true;
        } else if (opcion == 1) {
            registrarCliente(sistema);
        } else if (opcion == 2) {
            listarClientes(sistema);
        } else if (opcion == 3) {
            registrarVenta(sistema);
        } else if (opcion == 4) {
            listarVentas(sistema);
        } else if (opcion == 5) {
            detalleVenta(sistema);
        } else if (opcion == 6) {
            anularVenta(sistema);
        }
    }
}
