// MODULO_ALMACEN_INVENTARIO_H
#include "inventario.h"

#include <iomanip>
#include <iostream>
#include <vector>

#include "menu.h"
#include "productos.h"
#include "validaciones.h"

using namespace std;

// ============================================================================
//  RF-13 / RF-14 / RF-18
//  Punto UNICO de escritura del historial de inventario.
//  Compras y ventas llaman a esta funcion para que el historial quede
//  siempre sincronizado con los cambios reales de stock (RF-49).
// ============================================================================
void registrarMovimiento(Sistema& sistema,
                         const Producto& producto,
                         int cantidad,
                         const string& tipo,
                         const string& motivo) {
    MovimientoInventario registro;
    registro.productoId     = producto.id;
    registro.nombreProducto = producto.nombre;
    registro.cantidad       = cantidad;
    registro.tipo           = tipo;
    registro.motivo         = motivo;

    sistema.movimientos.push_back(registro);
}

// ----------------------------------------------------------------------------
//  Funcion auxiliar interna: calcula cuantas unidades de un producto
//  ya estan comprometidas en las lineas de una operacion (compra/venta).
//  Sirve para validar que no se exceda CANTIDAD_MAXIMA.
// ----------------------------------------------------------------------------
static int unidadesYaComprometidas(const vector<class LineaOperacion>& lineas, int idProducto) {
    int acumulado = 0;
    for (size_t i = 0; i < lineas.size(); ++i) {
        if (lineas[i].productoId == idProducto) {
            acumulado += lineas[i].cantidad;
        }
    }
    return acumulado;
}

// ============================================================================
//  Clasificacion de existencias (usada por alertas y por reportes)
// ============================================================================
string estadoExistencias(const Sistema& sistema, const Producto& producto) {
    if (producto.cantidad == 0) {
        return "AGOTADO";
    }
    const int umbral = sistema.umbralBajoInventario;
    if (producto.cantidad < umbral) {
        return "BAJO";
    }
    return "OK";
}

// ============================================================================
//  Total de unidades fisicas almacenadas
// ============================================================================
int totalUnidades(const Sistema& sistema) {
    int suma = 0;
    for (size_t indice = 0; indice < sistema.productos.size(); ++indice) {
        suma += sistema.productos[indice].cantidad;
    }
    return suma;
}

// ============================================================================
//  RF-16: valor economico total del inventario
//  Formula: sumatoria( cantidad * precioCompra ) de cada producto.
// ============================================================================
double calcularValorInventario(const Sistema& sistema) {
    double valorAcumulado = 0.0;
    for (size_t indice = 0; indice < sistema.productos.size(); ++indice) {
        const Producto& articulo = sistema.productos[indice];
        valorAcumulado += articulo.cantidad * articulo.precioCompra;
    }
    return valorAcumulado;
}

// ----------------------------------------------------------------------------
//  Helper interno: imprime una tabla de productos con su stock y estado.
//  Se reutiliza en consultarExistencias y en alertaBajoInventario.
// ----------------------------------------------------------------------------
static void desplegarTablaExistencias(const Sistema& sistema, const vector<Producto>& lista) {
    cout << left << setw(6)  << "ID"
                  << setw(28) << "Producto"
         << right << setw(10) << "Stock"
                  << "   Estado\n";
    cout << string(56, '-') << "\n";

    for (size_t indice = 0; indice < lista.size(); ++indice) {
        const Producto& articulo = lista[indice];
        cout << left  << setw(6)  << articulo.id
                      << setw(28) << articulo.nombre.substr(0, 27)
             << right << setw(10) << articulo.cantidad
                      << "   " << estadoExistencias(sistema, articulo) << "\n";
    }
}

// ============================================================================
//  RF-12: consultar existencias (listado general)
// ============================================================================
void consultarExistencias(const Sistema& sistema) {
    if (sistema.productos.empty()) {
        cout << "  No hay productos registrados en el catalogo.\n";
        return;
    }

    cout << "\n=== EXISTENCIAS (umbral de bajo inventario: "
         << sistema.umbralBajoInventario << " unidades) ===\n";
    desplegarTablaExistencias(sistema, sistema.productos);
}

// ============================================================================
//  RF-13: entrada manual de mercancia (hallazgos, regalos, nacimientos...)
//  No afecta a la caja: las entradas pagadas se registran como compras.
// ============================================================================
void entradaMercancia(Sistema& sistema) {
    int posicion = seleccionarProducto(sistema);
    if (posicion == -1) {
        return;
    }

    Producto& articulo = sistema.productos[posicion];
    cout << "Stock actual de " << articulo.nombre << ": " << articulo.cantidad << "\n";

    int unidades = leerEntero("Unidades que ingresan: ", 1, CANTIDAD_MAXIMA);

    // Validacion: no exceder la capacidad maxima del almacen
    if (articulo.cantidad + unidades > CANTIDAD_MAXIMA) {
        cout << "  [!] El almacen no admite mas de " << CANTIDAD_MAXIMA
             << " unidades de un mismo producto.\n";
        return;
    }
     string justificacion = leerTexto("Motivo de la entrada: ");
    articulo.cantidad += unidades;
    registrarMovimiento(sistema, articulo, unidades, "ENTRADA", justificacion);

    cout << "  [OK] Entrada registrada. Nuevas existencias: "
         << articulo.cantidad << "\n";
}

// ============================================================================
//  RF-14: salida justificada de mercancia
//  No se permite retirar mas unidades de las disponibles.
// ============================================================================
void salidaMercancia(Sistema& sistema) {
    int posicion = seleccionarProducto(sistema);
    if (posicion == -1) {
        return;
    }

    Producto& articulo = sistema.productos[posicion];
    if (articulo.cantidad == 0) {
        cout << "  [!] " << articulo.nombre
             << " esta agotado; no se puede retirar nada.\n";
        return;
    }

    cout << "Stock actual de " << articulo.nombre << ": " << articulo.cantidad << "\n";
    int unidades = leerEntero("Unidades que salen: ", 1, CANTIDAD_MAXIMA);

    // Validacion: no retirar mas de lo disponible
    if (unidades > articulo.cantidad) {
        cout << "  [!] No se pueden retirar " << unidades
             << " unidades: solo hay " << articulo.cantidad << ".\n";
        return;
    }

    string justificacion = leerTexto("Motivo de la salida (merma, consumo propio...): ");
    articulo.cantidad -= unidades;
    registrarMovimiento(sistema, articulo, unidades, "SALIDA", justificacion);

    cout << "  [OK] Salida registrada. Nuevas existencias: "
         << articulo.cantidad << "\n";
}

// ============================================================================
//  RF-15: alerta de bajo inventario
//  Recorre el catalogo y muestra los productos con stock por debajo del
//  umbral configurado en sistema.umbralBajoInventario.
// ============================================================================
void alertaBajoInventario(const Sistema& sistema) {
    if (sistema.productos.empty()) {
        cout << "  No hay productos registrados en el catalogo.\n";
        return;
    }

    vector<Producto> productosBajos;
    for (size_t indice = 0; indice < sistema.productos.size(); ++indice) {
        const Producto& articulo = sistema.productos[indice];
        if (articulo.cantidad < sistema.umbralBajoInventario) {
            productosBajos.push_back(articulo);
        }
    }

    cout << "\n=== PRODUCTOS POR DEBAJO DE "
         << sistema.umbralBajoInventario << " UNIDADES ===\n";

    if (productosBajos.empty()) {
        cout << "  Ningun producto tiene existencias bajas. "
             << "Los caballos comeran tranquilos.\n";
    } else {
        desplegarTablaExistencias(sistema, productosBajos);
    }
}

// ============================================================================
//  RF-16: mostrar el valor del inventario
//  Muestra la tabla de productos con su valor individual y el total.
// ============================================================================
void mostrarValorInventario(const Sistema& sistema) {
    if (sistema.productos.empty()) {
        cout << "  No hay productos registrados. Valor del inventario: $0.00\n";
        return;
    }

    cout << "\n=== VALOR DEL INVENTARIO (cantidad x precio de compra) ===\n";
    cout << left  << setw(6)  << "ID"
                  << setw(28) << "Producto"
         << right << setw(10) << "Stock"
                  << setw(12) << "P. compra"
                  << setw(14) << "Valor" << "\n";
    cout << string(70, '-') << "\n";

    for (size_t indice = 0; indice < sistema.productos.size(); ++indice) {
        const Producto& articulo = sistema.productos[indice];
        double valorFila = articulo.cantidad * articulo.precioCompra;

        cout << left  << setw(6)  << articulo.id
                      << setw(28) << articulo.nombre.substr(0, 27)
             << right << setw(10) << articulo.cantidad
                      << setw(12) << articulo.precioCompra
                      << setw(14) << valorFila << "\n";
    }
    cout << string(70, '-') << "\n"
         << "VALOR TOTAL: $" << calcularValorInventario(sistema) << "\n";
}

// ============================================================================
//  RF-17: producto mas y menos abundante
//  Si hay empates, se listan TODOS los productos que empatan.
// ============================================================================
void productosMasYMenosAbundantes(const Sistema& sistema) {
    if (sistema.productos.empty()) {
        cout << "  No hay productos en el catalogo.\n";
        return;
    }

    int cantidadMaxima = sistema.productos[0].cantidad;
    int cantidadMinima = sistema.productos[0].cantidad;

    for (size_t indice = 1; indice < sistema.productos.size(); ++indice) {
        int stockActual = sistema.productos[indice].cantidad;
        if (stockActual > cantidadMaxima) cantidadMaxima = stockActual;
        if (stockActual < cantidadMinima) cantidadMinima = stockActual;
    }

    cout << "\n>> Mas abundante(s) con " << cantidadMaxima << " unidades:\n";
    for (size_t indice = 0; indice < sistema.productos.size(); ++indice) {
        if (sistema.productos[indice].cantidad == cantidadMaxima) {
            cout << "   [" << sistema.productos[indice].id << "] "
                 << sistema.productos[indice].nombre << "\n";
        }
    }

    cout << "\n>> Menos abundante(s) con " << cantidadMinima << " unidades:\n";
    for (size_t indice = 0; indice < sistema.productos.size(); ++indice) {
        if (sistema.productos[indice].cantidad == cantidadMinima) {
            cout << "   [" << sistema.productos[indice].id << "] "
                 << sistema.productos[indice].nombre << "\n";
        }
    }
}

// ============================================================================
//  RF-18: historial de movimientos (entradas y salidas)
// ============================================================================
void historialMovimientos(const Sistema& sistema) {
    if (sistema.movimientos.empty()) {
        cout << "  Todavia no hay movimientos de inventario.\n";
        return;
    }

    cout << "\n=== HISTORIAL DE MOVIMIENTOS (orden cronologico) ===\n";
    cout << left  << setw(5)  << "No."
                  << setw(10) << "Tipo"
                  << setw(6)  << "ID"
                  << setw(26) << "Producto"
         << right << setw(10) << "Cantidad"
                  << "   Motivo\n";
    cout << string(80, '-') << "\n";

    for (size_t indice = 0; indice < sistema.movimientos.size(); ++indice) {
        const MovimientoInventario& mov = sistema.movimientos[indice];
        cout << left  << setw(5)  << (indice + 1)
                      << setw(10) << mov.tipo
                      << setw(6)  << mov.productoId
                      << setw(26) << mov.nombreProducto.substr(0, 25)
             << right << setw(10) << mov.cantidad
                      << "   " << mov.motivo << "\n";
    }
}

// ============================================================================
//  Menu del modulo Inventario
// ============================================================================
void menuInventario(Sistema& sistema) {
    const string TITULO = "INVENTARIO Y ALMACEN";
    const vector<string> OPCIONES = {
        "Consultar existencias",
        "Registrar entrada al almacen",
        "Registrar salida del almacen",
        "Productos con bajo inventario",
        "Valor economico del inventario",
        "Producto mas y menos abundante",
        "Historial de movimientos"
    };

    int seleccion;
    do {
        seleccion = elegirOpcion(TITULO, OPCIONES);

        switch (seleccion) {
            case 1: consultarExistencias(sistema);          break;
            case 2: entradaMercancia(sistema);              break;
            case 3: salidaMercancia(sistema);               break;
            case 4: alertaBajoInventario(sistema);          break;
            case 5: mostrarValorInventario(sistema);        break;
            case 6: productosMasYMenosAbundantes(sistema);  break;
            case 7: historialMovimientos(sistema);          break;
            default: break;   // 0 = volver al menu anterior
        }
    } while (seleccion != 0);
}
