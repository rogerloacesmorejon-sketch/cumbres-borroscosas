//reportes.cpp
#include "reportes.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "finanzas.h"
#include "inventario.h"
#include "menu.h"

using namespace std;

// ------------------------------------------------------------
//  Estructura interna del módulo
//  (no se expone en el .h porque es un detalle de implementación)
// ------------------------------------------------------------
namespace {

struct EstadisticaProducto {
    int    productoId;
    string nombre;
    int    unidades;
    double importe;
    double costo;
};

// --- Ventas válidas (las anuladas no cuentan en ninguna estadística) ---

int contarVentasValidas(const Sistema& sistema) {
    int total = 0;
    for (const Venta& v : sistema.ventas) {
        if (!v.anulada) total++;
    }
    return total;
}

double importeVentasValidas(const Sistema& sistema) {
    double total = 0;
    for (const Venta& v : sistema.ventas) {
        if (!v.anulada) total += v.total;
    }
    return total;
}

// --- Una fila por producto del catálogo (aunque no se haya vendido)
//     más los productos ya eliminados que aparezcan en ventas. ---
vector<EstadisticaProducto> calcularVentasPorProducto(const Sistema& sistema) {
    vector<EstadisticaProducto> estadisticas;
    for (const Producto& p : sistema.productos) {
        estadisticas.push_back({p.id, p.nombre, 0, 0.0, 0.0});
    }
    for (const Venta& v : sistema.ventas) {
        if (v.anulada) continue;
        for (const LineaOperacion& linea : v.lineas) {
            size_t i = 0;
            while (i < estadisticas.size() &&
                   estadisticas[i].productoId != linea.productoId) {
                i++;
            }
            if (i == estadisticas.size()) {
                estadisticas.push_back({linea.productoId, linea.nombreProducto, 0, 0.0, 0.0});
            }
            estadisticas[i].unidades += linea.cantidad;
            estadisticas[i].importe  += linea.cantidad * linea.precioUnitario;
            estadisticas[i].costo    += linea.cantidad * linea.costoUnitario;
        }
    }
    return estadisticas;
}

// --- Tabla reutilizada por RF-41 y RF-42 ---
void imprimirEstadisticas(const vector<EstadisticaProducto>& lista, bool numerar) {
    cout << left  << setw(6)  << (numerar ? "Pos." : "")
                  << setw(6)  << "ID"
                  << setw(28) << "Producto"
         << right << setw(10) << "Unidades"
                  << setw(14) << "Importe" << "\n"
         << string(64, '-') << "\n";

    for (size_t i = 0; i < lista.size(); i++) {
        cout << left  << setw(6)  << (numerar ? to_string(i + 1) : "")
                      << setw(6)  << lista[i].productoId
                      << setw(28) << lista[i].nombre.substr(0, 27)
             << right << setw(10) << lista[i].unidades
                      << setw(14) << fixed << setprecision(2) << lista[i].importe
                      << "\n";
    }
}

// --- Comparadores para el ranking (RF-42) ---
bool masUnidades(const EstadisticaProducto& a, const EstadisticaProducto& b) {
    return a.unidades > b.unidades;
}

bool masImporte(const EstadisticaProducto& a, const EstadisticaProducto& b) {
    return a.importe > b.importe;
}

} // namespace

// ============================================================
//  RF-37 — Resumen general
// ============================================================
void resumenGeneral(const Sistema& sistema) {
    int    anuladas  = static_cast<int>(sistema.ventas.size()) - contarVentasValidas(sistema);
    double ingresos  = totalIngresos(sistema);
    double gastos    = totalGastos(sistema);

    cout << "\n--- Resumen general ---\n"
         << "  Productos en catalogo:   " << sistema.productos.size() << "\n"
         << "  Unidades en inventario:  " << totalUnidades(sistema) << "\n"
         << "  Valor del inventario:    $" << calcularValorInventario(sistema) << "\n"
         << "  Ventas válidas:          " << contarVentasValidas(sistema)
         << " (anuladas: "                << anuladas << ")\n"
         << "  Compras:                 " << sistema.compras.size() << "\n"
         << "  Ingresos:                $" << ingresos << "\n"
         << "  Gastos:                  $" << gastos   << "\n"
         << "  Balance:                 $" << (ingresos - gastos) << "\n"
         << "  Caja disponible:         $" << cajaActual(sistema) << "\n";
}

// ============================================================
//  RF-38 — Promedio de precios de venta
// ============================================================
void promedioPrecios(const Sistema& sistema) {
    if (sistema.productos.empty()) {
        cout << "  No hay productos registrados: no se puede calcular el promedio.\n";
        return;
    }
    double suma = 0.0;
    for (const Producto& p : sistema.productos) suma += p.precioVenta;
    cout << "  Precio de venta promedio de " << sistema.productos.size()
         << " producto(s): $" << suma / sistema.productos.size() << "\n";
}

// ============================================================
//  RF-39 — Promedio de ventas
// ============================================================
void promedioVentas(const Sistema& sistema) {
    int cantidad = contarVentasValidas(sistema);
    if (cantidad == 0) {
        cout << "  No existen ventas validas: no hay datos para calcular el promedio.\n";
        return;
    }
    cout << "  Importe promedio de " << cantidad << " venta(s): $"
         << importeVentasValidas(sistema) / cantidad << "\n";
}

// ============================================================
//  RF-41 — Ventas por producto
// ============================================================
void ventasPorProducto(const Sistema& sistema) {
    vector<EstadisticaProducto> estadisticas = calcularVentasPorProducto(sistema);
    if (estadisticas.empty()) {
        cout << "  No hay productos ni ventas registrados.\n";
        return;
    }
    cout << "\n--- Ventas por producto ---\n";
    imprimirEstadisticas(estadisticas, false);
}

// ============================================================
//  RF-40 — Producto más vendido (incluye empates)
// ============================================================
void productoMasVendido(const Sistema& sistema) {
    vector<EstadisticaProducto> estadisticas = calcularVentasPorProducto(sistema);
    int maximo = 0;
    for (const EstadisticaProducto& e : estadisticas) {
        maximo = max(maximo, e.unidades);
    }
    if (maximo == 0) {
        cout << "  Todavia no se ha vendido ningun producto.\n";
        return;
    }
    cout << "Producto(s) mas vendido(s) con " << maximo << " unidades:\n";
    for (const EstadisticaProducto& e : estadisticas) {
        if (e.unidades == maximo) {
            cout << "  - [" << e.productoId << "] " << e.nombre << "\n";
        }
    }
}

// ============================================================
//  RF-42 — Ranking por unidades o por ingresos
// ============================================================
void rankingProductos(const Sistema& sistema) {
    vector<EstadisticaProducto> vendidos;
    for (const EstadisticaProducto& e : calcularVentasPorProducto(sistema)) {
        if (e.unidades > 0) vendidos.push_back(e);
    }
    if (vendidos.empty()) {
        cout << "  Todavia no se ha vendido ningun producto: no hay ranking.\n";
        return;
    }

    int criterio = elegirOpcion("RANKING",
                                {"Por unidades vendidas", "Por ingresos generados"});
    if (criterio == 0) return;

    // stable_sort mantiene el orden original entre empatados.
    stable_sort(vendidos.begin(), vendidos.end(),
                criterio == 1 ? masUnidades : masImporte);

    cout << "\n--- Ranking por "
         << (criterio == 1 ? "unidades vendidas" : "ingresos generados") << " ---\n";
    imprimirEstadisticas(vendidos, true);
}
// ============================================================
//  RF-43 — Estadísticas de inventario
// ============================================================
void estadisticasInventario(const Sistema& sistema) {
    if (sistema.productos.empty()) {
        cout << "  No hay productos registrados.\n";
        return;
    }
    int agotados = 0, bajos = 0, disponibles = 0;
    for (const Producto& p : sistema.productos) {
        string estado = estadoExistencias(sistema, p);
        if      (estado == "AGOTADO") agotados++;
        else if (estado == "BAJO")    bajos++;
        else                          disponibles++;
    }
    cout << "\n--- Estadisticas de inventario (umbral: "
         << sistema.umbralBajoInventario << ") ---\n"
         << "  Agotados (0 unidades):        " << agotados    << "\n"
         << "  Existencias bajas:            " << bajos       << "\n"
         << "  Disponibles (>= umbral):      " << disponibles << "\n";
}

// ============================================================
//  RF-44 — Informe de rentabilidad
// ============================================================
void informeRentabilidad(const Sistema& sistema) {
    if (contarVentasValidas(sistema) == 0) {
        cout << "  No existen ventas válidas: no hay datos para estimar la rentabilidad.\n";
        return;
    }

    double ingresos = 0.0, costo = 0.0;
    for (const EstadisticaProducto& e : calcularVentasPorProducto(sistema)) {
        ingresos += e.importe;
        costo    += e.costo;
    }
    double beneficio = ingresos - costo;
    double margen    = (ingresos > 0.0) ? (beneficio / ingresos * 100.0) : 0.0;

    cout << "\n--- Informe de rentabilidad ---\n"
         << "  Ingresos por ventas:             $" << ingresos  << "\n"
         << "  Costo de los productos vendidos: $" << costo     << "\n"
         << "  Beneficio bruto:                 $" << beneficio << "\n"
         << "  Margen sobre ventas:             "  << margen    << " %\n"
         << "Criterio: por cada unidad vendida (ventas no anuladas) se resta el precio de compra\n"
         << "que tenia el producto en el momento de la venta. No incluye otros gastos de caja.\n";
}

// ============================================================
//  Menú del módulo (RF-01 / RF-02)
// ============================================================
void menuReportes(const Sistema& sistema) {
    while (true) {
        int opcion = elegirOpcion("REPORTES",
                                  {"Resumen general",
                                   "Promedio de precios de venta",
                                   "Promedio de ventas",
                                   "Ventas por producto",
                                   "Producto mas vendido",
                                   "Ranking de productos",
                                   "Estadisticas de inventario",
                                   "Informe de rentabilidad"});

        switch (opcion) {
            case 0: return;
            case 1: resumenGeneral(sistema);         break;
            case 2: promedioPrecios(sistema);        break;
            case 3: promedioVentas(sistema);         break;
            case 4: ventasPorProducto(sistema);      break;
            case 5: productoMasVendido(sistema);     break;
            case 6: rankingProductos(sistema);       break;
            case 7: estadisticasInventario(sistema); break;
            case 8: informeRentabilidad(sistema);    break;
        }
    }
}
