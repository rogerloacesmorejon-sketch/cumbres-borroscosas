 // MODULO_CAJA_FINANCIERO_.cpp
#include "finanzas.h"

#include <iomanip>
#include <iostream>
#include <vector>

#include "menu.h"
#include "validaciones.h"

using namespace std;

// ============================================================================
//  RF-32 / RF-33 / RF-49
//  Punto unico de entrada para cualquier movimiento monetario.
//  Otros modulos (ventas, compras) llaman a esta funcion para que la caja
//  quede siempre sincronizada con el resto del sistema.
// ============================================================================
void registrarMovimientoCaja(Sistema& sistema,
                             const string& tipo,
                             const string& concepto,
                             const string& categoria,
                             double importe) {
    MovimientoCaja movimiento;
    movimiento.tipo      = tipo;
    movimiento.concepto  = concepto;
    movimiento.categoria = categoria;
    movimiento.importe   = importe;

    sistema.caja.push_back(movimiento);
}

// ----------------------------------------------------------------------------
//  Funcion auxiliar interna (static = visible solo dentro de este .cpp).
//  Recorre el vector de movimientos y acumula los importes cuyo tipo
//  coincida con el solicitado ("INGRESO" o "GASTO").
// ----------------------------------------------------------------------------
static double acumularPorTipo(const Sistema& sistema, const string& tipoBuscado) {
    double acumulado = 0.0;
    for (size_t indice = 0; indice < sistema.caja.size(); ++indice) {
        const MovimientoCaja& actual = sistema.caja[indice];
        if (actual.tipo == tipoBuscado) {
            acumulado += actual.importe;
        }
    }
    return acumulado;
}

// ============================================================================
//  RF-34 / RF-35: totales y saldo disponible
// ============================================================================
double totalIngresos(const Sistema& sistema) {
    return acumularPorTipo(sistema, "INGRESO");
}

double totalGastos(const Sistema& sistema) {
    return acumularPorTipo(sistema, "GASTO");
}

double cajaActual(const Sistema& sistema) {
    // Formula: saldo = saldo heredado + ingresos - gastos
    double saldo = sistema.cajaInicial;
    saldo += totalIngresos(sistema);
    saldo -= totalGastos(sistema);
    return saldo;
}

// ============================================================================
//  RF-32: registrar ingreso manual (no procedente de una venta)
// ============================================================================
void registrarIngreso(Sistema& sistema) {
    cout << "\n>>> Alta de ingreso manual\n";

    string concepto = leerTexto("Descripcion del ingreso (ej. alquiler de tierras): ");
    double importe  = leerDecimal("Monto: $", PRECIO_MINIMO, IMPORTE_MAXIMO);

    registrarMovimientoCaja(sistema, "INGRESO", concepto, "Ingreso extra", importe);

    cout << "  [OK] Ingreso registrado.\n"
         << "       Saldo actual en caja: $" << cajaActual(sistema) << "\n";
}

// ============================================================================
//  RF-33 + RF-36: registrar gasto con control de fondos.
//  Si el importe supera el saldo disponible, la operacion se rechaza y
//  NO se registra en el vector, garantizando que la caja nunca quede
//  en negativo.
// ============================================================================
void registrarGasto(Sistema& sistema) {
    cout << "\n>>> Alta de gasto\n";

    string concepto  = leerTexto("Descripcion del gasto (ej. forraje para caballos): ");
    string categoria = leerTexto("Categoria (ej. mantenimiento, salarios): ");
    double importe   = leerDecimal("Monto: $", PRECIO_MINIMO, IMPORTE_MAXIMO);

    // --- RF-36: validacion de fondos disponibles ---
    double saldoDisponible = cajaActual(sistema);
    if (importe > saldoDisponible) {
        cout << "  [X] Gasto RECHAZADO: la caja solo dispone de $"
             << saldoDisponible << " y se intento gastar $"
             << importe << ".\n"
             << "      La venganza tendra que esperar.\n";
        return;
    }

    registrarMovimientoCaja(sistema, "GASTO", concepto, categoria, importe);

    cout << "  [OK] Gasto registrado.\n"
         << "       Saldo actual en caja: $" << cajaActual(sistema) << "\n";
}

// ============================================================================
//  RF-34: balance de la sesion (ingresos - gastos)
// ============================================================================
void consultarBalance(const Sistema& sistema) {
    double entradas  = totalIngresos(sistema);
    double salidas   = totalGastos(sistema);
    double resultado = entradas - salidas;

    cout << "\n=== BALANCE DE LA SESION ===\n";
    cout << "  Ingresos totales : $" << entradas  << "\n";
    cout << "  Gastos totales   : $" << salidas   << "\n";
    cout << "  Resultado        : $" << resultado;

    if (resultado > 0.0) {
        cout << "   (superavit)\n";
    } else if (resultado < 0.0) {
        cout << "   (deficit)\n";
    } else {
        cout << "   (equilibrio)\n";
    }
}

// ============================================================================
//  RF-35: estado completo de la caja (resumen + detalle de movimientos)
// ============================================================================
void consultarCaja(const Sistema& sistema) {
    cout << "\n=== ESTADO DE LA CAJA ===\n";
    cout << "  Saldo heredado     : $" << sistema.cajaInicial    << "\n";
    cout << "  (+) Ingresos       : $" << totalIngresos(sistema) << "\n";
    cout << "  (-) Gastos         : $" << totalGastos(sistema)   << "\n";
    cout << "  ------------------------------\n";
    cout << "  = Saldo disponible : $" << cajaActual(sistema)    << "\n";

    // RF-48: manejo de estado vacio
    if (sistema.caja.empty()) {
        cout << "  (Aun no se han registrado movimientos en la caja)\n";
        return;
    }

    cout << "\n  Detalle de movimientos:\n";
    cout << left  << setw(4)  << "No."
                  << setw(9)  << "Tipo"
                  << setw(34) << "Concepto"
                  << setw(18) << "Categoria"
         << right << setw(12) << "Importe" << "\n";
    cout << string(77, '=') << "\n";
    for (size_t idx = 0; idx < sistema.caja.size(); ++idx) {
        const MovimientoCaja& mov = sistema.caja[idx];
        cout << left  << setw(4)  << (idx + 1)
                      << setw(9)  << mov.tipo
                      << setw(34) << mov.concepto.substr(0, 33)
                      << setw(18) << mov.categoria.substr(0, 17)
             << right << setw(12) << mov.importe << "\n";
    }
}

// ============================================================================
//  Menu del modulo Finanzas
// ============================================================================
void menuFinanzas(Sistema& sistema) {
    const string TITULO = "FINANZAS";
    const vector<string> OPCIONES = {
        "Anotar ingreso manual",
        "Anotar gasto",
        "Ver balance",
        "Ver estado de caja"
    };

    int eleccion;
    do {
        eleccion = elegirOpcion(TITULO, OPCIONES);

        switch (eleccion) {
            case 1: registrarIngreso(sistema); break;
            case 2: registrarGasto(sistema);   break;
            case 3: consultarBalance(sistema); break;
            case 4: consultarCaja(sistema);    break;
            default: break;   // 0 = volver al menu anterior
        }
    } while (eleccion != 0);
}
