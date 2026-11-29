#include "datos.h"

#include <iostream>

#include "productos.h"

using namespace std;

void cargarDatosDemo(Sistema& sistema) {
    // id, nombre, categoría, precio compra, precio venta, cantidad.
    // Hay productos con stock bajo y uno agotado para poder demostrar las alertas.
    agregarProducto(sistema, {101, "Caballo de tiro", "Ganado", 120.00, 180.00, 4});
    agregarProducto(sistema, {102, "Oveja", "Ganado", 25.00, 40.00, 30});
    agregarProducto(sistema, {201, "Saco de trigo", "Granos", 8.00, 12.50, 50});
    agregarProducto(sistema, {202, "Saco de avena", "Granos", 6.00, 9.50, 3});
    agregarProducto(sistema, {301, "Arado de hierro", "Herramientas", 45.00, 70.00, 6});
    agregarProducto(sistema, {302, "Lampara de aceite", "Mercancia", 3.50, 6.00, 0});
    agregarProducto(sistema, {401, "Retrato de Catherine", "Objetos sentimentales", 200.00, 950.00, 1});

    sistema.proveedores.push_back({1, "Mercado de Gimmerton", "555-0101", "gimmerton@ejemplo.com"});
    sistema.proveedores.push_back({2, "Granja Thrushcross", "555-0202", "thrushcross@ejemplo.com"});

    sistema.clientes.push_back({1, "Edgar Linton", "linton@ejemplo.com"});
    sistema.clientes.push_back({2, "Nelly Dean", ""});
    sistema.clientes.push_back({3, "Hindley Earnshaw", ""});

    cout << "  Datos de demostracion cargados: " << sistema.productos.size() << " productos, "
         << sistema.proveedores.size() << " proveedores y " << sistema.clientes.size() << " clientes.\n";
}
