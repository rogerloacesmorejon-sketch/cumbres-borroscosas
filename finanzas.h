 // ============================================================================
//  Modulo: Caja y Control Financiero
//  Requisitos cubiertos: RF-32, RF-33, RF-34, RF-35, RF-36
//
//  Regla del negocio:
//      La caja jamas puede quedar con saldo negativo. Cualquier operacion
//      que intente gastar mas de lo disponible se rechaza antes de
//      registrarse, garantizando la consistencia de los datos.
// ============================================================================
#ifndef MODULO_CAJA_FINANCIERO_H
#define MODULO_CAJA_FINANCIERO_H

#include <string>

#include "modelos.h"

// ----- API compartida con otros modulos (ventas, compras, reportes) -----
void registrarMovimientoCaja(Sistema& sistema,
                             const std::string& tipo,
                             const std::string& concepto,
                             const std::string& categoria,
                             double importe);

double totalIngresos(const Sistema& sistema);
double totalGastos(const Sistema& sistema);
double cajaActual(const Sistema& sistema);

// ----- Operaciones invocadas desde el menu del modulo -----
void registrarIngreso(Sistema& sistema);
void registrarGasto(Sistema& sistema);
void consultarBalance(const Sistema& sistema);
void consultarCaja(const Sistema& sistema);
void menuFinanzas(Sistema& sistema);

#endif
