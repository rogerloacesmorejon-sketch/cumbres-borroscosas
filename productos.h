// productos.h
// Catálogo de productos: RF-05 a RF-11.
#ifndef PRODUCTOS_H
#define PRODUCTOS_H

#include <vector>

#include "modelos.h"

// --- Utilidades compartidas con otros módulos ---
void agregarProducto(Sistema& sistema, const Producto& producto);
int  buscarIndiceProducto(const Sistema& sistema, int id);   // -1 si no se halla
int  seleccionarProducto(const Sistema& sistema);            // -1 si no se halla
void imprimirTablaProductos(const std::vector<Producto>& lista);

// --- Operaciones del catálogo ---
void listarProductos(const Sistema& sistema);       // RF-06
void buscarProducto(const Sistema& sistema);        // RF-07
void registrarProducto(Sistema& sistema);           // RF-05, RF-10
void modificarProducto(Sistema& sistema);           // RF-08
void eliminarProducto(Sistema& sistema);            // RF-09
void filtrarProductos(const Sistema& sistema);      // RF-11
void menuProductos(Sistema& sistema);

#endif
