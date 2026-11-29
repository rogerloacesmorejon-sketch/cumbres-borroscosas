#ifndef REPORTES_H
#define REPORTES_H

#include "modelos.h" 

void resumenGeneral(const Sistema& sistema); 
void promedioPrecios(const Sistema& sistema); 
void promedioVentas(const Sistema& sistema); 
void ventasPorProducto(const Sistema& sistema); 
void productoMasVendido(const Sistema& sistema); 
void rankingProductos(const Sistema& sistema);
void estadisticasInventario(const Sistema& sistema);
void informeRentabilidad(const Sistema& sistema);

void menuReportes(const Sistema& sistema); 

#endif 
