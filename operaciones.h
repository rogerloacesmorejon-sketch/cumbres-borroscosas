// Utilidades para las líneas de producto que comparten compras y ventas.
#ifndef OPERACIONES_H
#define OPERACIONES_H

#include <vector>

#include "modelos.h"

// Si el producto ya está en la lista, suma la cantidad en vez de duplicar la línea.
void agregarLinea(std::vector<LineaOperacion>& lineas, const Producto& producto, int cantidad,
                  double precioUnitario);
int cantidadEnLineas(const std::vector<LineaOperacion>& lineas, int productoId);
double calcularTotalLineas(const std::vector<LineaOperacion>& lineas);
void imprimirLineas(const std::vector<LineaOperacion>& lineas);

#endif
