#include "compras.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "finanzas.h"
#include "inventario.h"
#include "menu.h"
#include "operaciones.h"
#include "productos.h"
#include "validaciones.h"

using namespace std;

// ============================================================================
//  Busqueda de proveedor por ID. Devuelve el indice en el vector o -1.
// ============================================================================
int buscarIndiceProveedor(const Sistema& sistema, int id) {
    for (size_t posicion = 0; posicion < sistema.proveedores.size(); ++posicion) {
        if (sistema.proveedores[posicion].id == id) {
            return static_cast<int>(posicion);
        }
    }
    return -1;
}

// ----------------------------------------------------------------------------
//  Helper interno: imprime una tabla de proveedores.
// ----------------------------------------------------------------------------
static void desplegarTablaProveedores(const vector<Proveedor>& lista) {
    cout << left << setw(6)  << "ID"
                  << setw(28) << "Nombre"
                  << setw(16) << "Telefono"
                  << "Email\n";
    cout << string(76, '-') << "\n";

    for (size_t i = 0; i < lista.size(); ++i) {
        const Proveedor& prov = lista[i];
        cout << left << setw(6)  << prov.id
                      << setw(28) << prov.nombre.substr(0, 27)
                      << setw(16) << prov.telefono
                      << prov.email << "\n";
    }
}

// ----------------------------------------------------------------------------
//  Helper interno: filtra proveedores por coincidencia parcial en el nombre.
// ----------------------------------------------------------------------------
static vector<Proveedor> filtrarProveedoresPorNombre(const Sistema& sistema,
                                                     const string& textoBuscado) {
    vector<Proveedor> coincidencias;
    string patron = aMinusculas(textoBuscado);

    for (size_t i = 0; i < sistema.proveedores.size(); ++i) {
        const Proveedor& prov = sistema.proveedores[i];
        if (aMinusculas(prov.nombre).find(patron) != string::npos) {
            coincidencias.push_back(prov);
        }
    }
    return coincidencias;
}

// ----------------------------------------------------------------------------
//  Helper interno: captura interactivamente las lineas de una compra.
//  Devuelve las lineas seleccionadas; si el usuario cancela, devuelve vacio.
// ----------------------------------------------------------------------------
static vector<LineaOperacion> capturarLineasCompra(Sistema& sistema) {
    vector<LineaOperacion> lineas;
    bool continuar = true;

    while (continuar) {
        int idProducto = leerEntero("ID del producto (0 para finalizar): ", 0, ID_MAXIMO);

        if (idProducto == 0) {
            continuar = false;
        } else {
            int posicion = buscarIndiceProducto(sistema, idProducto);
            if (posicion == -1) {
                cout << "  [!] No existe producto con ese ID.\n";
            } else {
                const Producto& articulo = sistema.productos[posicion];
                int unidades = leerEntero("Cantidad de " + articulo.nombre + ": ",
                                          1, CANTIDAD_MAXIMA);
                int yaEnLineas = cantidadEnLineas(lineas, articulo.id);

                if (articulo.cantidad + yaEnLineas + unidades > CANTIDAD_MAXIMA) {
                    cout << "  [!] El almacen no admite tantas unidades de "
                         << articulo.nombre << ".\n";
                } else {
                    agregarLinea(lineas, articulo, unidades, articulo.precioCompra);
                    cout << "  [OK] Anadido. Subtotal: $"
                         << calcularTotalLineas(lineas) << "\n";
                }
            }
        }
    }
    return lineas;
}
// ============================================================================
//  RF-19: registrar proveedor
// ============================================================================
void registrarProveedor(Sistema& sistema) {
    cout << "\n>>> Alta de proveedor\n";

    int id = leerEntero("ID del proveedor (1-99999): ", 1, ID_MAXIMO);
    if (buscarIndiceProveedor(sistema, id) != -1) {
        cout << "  [!] Ya existe un proveedor con el ID " << id
             << ". Registro cancelado.\n";
        return;
    }

    Proveedor nuevo;
    nuevo.id       = id;
    nuevo.nombre   = leerTexto("Nombre: ");
    nuevo.telefono = leerTexto("Telefono: ");
    nuevo.email    = leerTexto("Email: ");

    sistema.proveedores.push_back(nuevo);
    cout << "  [OK] Proveedor \"" << nuevo.nombre << "\" registrado.\n";
}

// ============================================================================
//  RF-20: listar proveedores
// ============================================================================
void listarProveedores(const Sistema& sistema) {
    if (sistema.proveedores.empty()) {
        cout << "  No hay proveedores registrados en el sistema.\n";
        return;
    }

    cout << "\n=== PROVEEDORES REGISTRADOS ===\n";
    desplegarTablaProveedores(sistema.proveedores);
}

// ============================================================================
//  RF-20: buscar proveedor por ID o por nombre
// ============================================================================
void buscarProveedor(const Sistema& sistema) {
    if (sistema.proveedores.empty()) {
        cout << "  No hay proveedores registrados en el sistema.\n";
        return;
    }

    int modo = elegirOpcion("BUSCAR PROVEEDOR",
                            {"Por ID", "Por nombre (o parte del nombre)"});

    vector<Proveedor> encontrados;

    if (modo == 1) {
        int idBuscado = leerEntero("ID del proveedor: ", 1, ID_MAXIMO);
        int posicion = buscarIndiceProveedor(sistema, idBuscado);
        if (posicion != -1) {
            encontrados.push_back(sistema.proveedores[posicion]);
        }
    } else if (modo == 2) {
        string texto = leerTexto("Texto a buscar: ");
        encontrados = filtrarProveedoresPorNombre(sistema, texto);
    } else {
        return;  // el usuario eligio volver
    }

    if (encontrados.empty()) {
        cout << "  [!] No se encontro ningun proveedor con ese criterio.\n";
    } else {
        cout << "\n>>> Resultados de la busqueda:\n";
        desplegarTablaProveedores(encontrados);
    }
}

// ============================================================================
//  RF-21 + RF-22 + RF-23: registrar compra
//
//  Flujo (todo validado ANTES de modificar datos, para cumplir RF-49):
//      1. Pedir proveedor y lineas (producto + cantidad).
//      2. Calcular total (RF-23).
//      3. Verificar fondos en caja.
//      4. Confirmar con el usuario.
//      5. Si todo OK:
//           - incrementar stock de cada producto (RF-22),
//           - registrar entradas en historial,
//           - registrar GASTO en caja,
//           - guardar la compra (RF-24).
// ============================================================================
void registrarCompra(Sistema& sistema) {
    if (sistema.proveedores.empty() || sistema.productos.empty()) {
        cout << "  [!] Para comprar hace falta al menos un proveedor y un producto registrados.\n";
        return;
    }

    cout << "\n>>> Registro de compra\n";

    int idProveedor = leerEntero("ID del proveedor: ", 1, ID_MAXIMO);
    int posicionProveedor = buscarIndiceProveedor(sistema, idProveedor);
    if (posicionProveedor == -1) {
        cout << "  [!] No existe ese proveedor. Compra cancelada.\n";
        return;
    }

    const Proveedor& proveedor = sistema.proveedores[posicionProveedor];
    cout << "Proveedor seleccionado: " << proveedor.nombre << "\n";
    // Paso 1: capturar lineas
    vector<LineaOperacion> lineas = capturarLineasCompra(sistema);
    if (lineas.empty()) {
        cout << "  Compra cancelada: no se anadio ningun producto.\n";
        return;
    }

    // Paso 2: calcular total (RF-23)
    double totalCompra = calcularTotalLineas(lineas);

    // Paso 3: verificar fondos
    cout << "\n>>> Resumen de la compra a " << proveedor.nombre << ":\n";
    imprimirLineas(lineas);

    double saldoDisponible = cajaActual(sistema);
    if (totalCompra > saldoDisponible) {
        cout << "  [!] Compra RECHAZADA: cuesta $" << totalCompra
             << " y la caja solo dispone de $" << saldoDisponible << ".\n";
        return;
    }

    // Paso 4: confirmar
    if (!confirmar("Confirmar la compra?")) {
        cout << "  Compra cancelada por el usuario.\n";
        return;
    }

    // Paso 5: aplicar todos los cambios de forma atomica
    Compra nuevaCompra;
    nuevaCompra.id              = sistema.siguienteCompraId++;
    nuevaCompra.proveedorId     = proveedor.id;
    nuevaCompra.nombreProveedor = proveedor.nombre;
    nuevaCompra.lineas          = lineas;
    nuevaCompra.total           = totalCompra;

    // 5a: actualizar inventario y registrar entradas (RF-22)
    for (size_t i = 0; i < lineas.size(); ++i) {
        const LineaOperacion& linea = lineas[i];
        int posicionProducto = buscarIndiceProducto(sistema, linea.productoId);
        Producto& articulo = sistema.productos[posicionProducto];
        articulo.cantidad += linea.cantidad;

        registrarMovimiento(sistema, articulo, linea.cantidad, "ENTRADA",
                            "Compra #" + to_string(nuevaCompra.id));
    }

    // 5b: registrar el gasto en caja
    registrarMovimientoCaja(sistema, "GASTO",
                            "Compra #" + to_string(nuevaCompra.id) +
                                " a " + proveedor.nombre,
                            "Compras", totalCompra);

    // 5c: guardar la compra en el historial (RF-24)
    sistema.compras.push_back(nuevaCompra);

    cout << "  [OK] Compra #" << nuevaCompra.id
         << " registrada. Inventario actualizado. Saldo actual: $"
         << cajaActual(sistema) << "\n";
}

// ============================================================================
//  RF-24: listar compras registradas
// ============================================================================
void listarCompras(const Sistema& sistema) {
    if (sistema.compras.empty()) {
        cout << "  No se ha registrado ninguna compra en esta sesion.\n";
        return;
    }

    cout << "\n=== COMPRAS REGISTRADAS ===\n";
    cout << left  << setw(6)  << "No."
                  << setw(30) << "Proveedor"
         << right << setw(12) << "Lineas"
                  << setw(14) << "Total" << "\n";
    cout << string(62, '-') << "\n";

    for (size_t i = 0; i < sistema.compras.size(); ++i) {
        const Compra& compra = sistema.compras[i];
        cout << left  << setw(6)  << compra.id
                      << setw(30) << compra.nombreProveedor.substr(0, 29)
             << right << setw(12) << compra.lineas.size()
                      << setw(14) << compra.total << "\n";
    }
}

// ============================================================================
//  RF-24: ver detalle de una compra
// ============================================================================
void detalleCompra(const Sistema& sistema) {
    if (sistema.compras.empty()) {
        cout << "  No se ha registrado ninguna compra en esta sesion.\n";
        return;
    }

    int idBuscado = leerEntero("Numero de compra: ", 1, ID_MAXIMO);

    for (size_t i = 0; i < sistema.compras.size(); ++i) {
        const Compra& compra = sistema.compras[i];
        if (compra.id == idBuscado) {
            cout << "\n>>> Compra #" << compra.id
                 << " - Proveedor: " << compra.nombreProveedor
                 << " (ID " << compra.proveedorId << ")\n";
            imprimirLineas(compra.lineas);
            return;
        }
    }
    cout << "  [!] No existe la compra #" << idBuscado << ".\n";
}

// ============================================================================
//  Menu del modulo Compras y Proveedores
// ============================================================================
void menuCompras(Sistema& sistema) {
    const string TITULO = "COMPRAS Y PROVEEDORES";
    const vector<string> OPCIONES = {
        "Registrar proveedor",
        "Listar proveedores",
        "Buscar proveedor",
        "Registrar compra",
        "Listar compras",
        "Ver detalle de una compra"
    };

    int seleccion;
    do {
        seleccion = elegirOpcion(TITULO, OPCIONES);

        switch (seleccion) {
            case 1: registrarProveedor(sistema); break;
            case 2: listarProveedores(sistema);  break;
            case 3: buscarProveedor(sistema);    break;
            case 4: registrarCompra(sistema);    break;
            case 5: listarCompras(sistema);      break;
            case 6: detalleCompra(sistema);      break;
            default: break;   // 0 = volver al menu anterior
        }
    } while (seleccion != 0);
}
