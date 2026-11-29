#ifndef VENTAS_H
#define VENTAS_H

#include "modelos.h"

// Módulo de ventas y clientes (RF-25 a RF-31)
void menuVentas(Sistema& sistema);

int  buscarIndiceCliente(const Sistema& sistema, int id);
void registrarCliente(Sistema& sistema);
void listarClientes(const Sistema& sistema);
void registrarVenta(Sistema& sistema);
void listarVentas(const Sistema& sistema);
void detalleVenta(const Sistema& sistema);
void anularVenta(Sistema& sistema);

#endif
