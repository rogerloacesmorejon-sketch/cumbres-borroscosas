 // ============================================================================
//  Modulo: Compras y Proveedores
//  Requisitos cubiertos: RF-19 a RF-24
//
//  Responsabilidades:
//      - Gestionar el catalogo de proveedores (RF-19, RF-20).
//      - Registrar compras con uno o varios productos (RF-21).
//      - Actualizar el inventario al confirmar la compra (RF-22).
//      - Calcular el importe total de la compra (RF-23).
//      - Consultar compras y ver su detalle (RF-24).
//
//  Integracion con otros modulos:
//      - Cada compra descuenta dinero de la caja (via finanzas).
//      - Cada compra registra entradas en el historial (via inventario).
//      - Toda validacion ocurre ANTES de modificar datos (RF-49).
// ============================================================================
#ifndef MODULO_COMPRAS_PROVEEDORES_H
#define MODULO_COMPRAS_PROVEEDORES_H

#include "modelos.h"

// Funcion auxiliar publica (usada por reportes, si aplica).
int buscarIndiceProveedor(const Sistema& sistema, int id);  // -1 si no existe

// ----- Operaciones invocadas desde el menu del modulo -----
void registrarProveedor(Sistema& sistema);       // RF-19
void listarProveedores(const Sistema& sistema);  // RF-20
void buscarProveedor(const Sistema& sistema);    // RF-20
void registrarCompra(Sistema& sistema);          // RF-21, RF-22, RF-23
void listarCompras(const Sistema& sistema);      // RF-24
void detalleCompra(const Sistema& sistema);      // RF-24
void menuCompras(Sistema& sistema);

#endif
