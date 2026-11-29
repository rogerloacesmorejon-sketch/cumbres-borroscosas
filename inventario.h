// ============================================================================
//  Modulo: Inventario y Almacen
//  Requisitos cubiertos: RF-12 a RF-18
//  Enfasis del equipo: RF-15, RF-16, RF-17, RF-18
//
//  Responsabilidades:
//      - Mantener actualizado el stock de cada producto.
//      - Alertar cuando un producto cae por debajo del umbral (RF-15).
//      - Calcular el valor economico del inventario (RF-16).
//      - Identificar el producto mas y menos abundante (RF-17).
//      - Conservar el historial de entradas y salidas (RF-18).
//
//  Regla de negocio:
//      El stock nunca puede superar CANTIDAD_MAXIMA ni quedar negativo.
//      Toda variacion de stock queda registrada en sistema.movimientos.
// ============================================================================
#ifndef MODULO_ALMACEN_INVENTARIO_H
#define MODULO_ALMACEN_INVENTARIO_H

#include <string>

#include "modelos.h"

// ----- API compartida con otros modulos (compras, ventas, reportes) -----
void registrarMovimiento(Sistema& sistema,
                         const Producto& producto,
                         int cantidad,
                         const std::string& tipo,
                         const std::string& motivo);

std::string estadoExistencias(const Sistema& sistema, const Producto& producto);  // AGOTADO / BAJO / OK
int totalUnidades(const Sistema& sistema);
double calcularValorInventario(const Sistema& sistema);

// ----- Operaciones invocadas desde el menu del modulo -----
void consultarExistencias(const Sistema& sistema);
void entradaMercancia(Sistema& sistema);
void salidaMercancia(Sistema& sistema);
void alertaBajoInventario(const Sistema& sistema);            // RF-15
void mostrarValorInventario(const Sistema& sistema);          // RF-16
void productosMasYMenosAbundantes(const Sistema& sistema);    // RF-17
void historialMovimientos(const Sistema& sistema);            // RF-18
void menuInventario(Sistema& sistema);

#endif
