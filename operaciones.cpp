#include "operaciones.h"

#include<bits/stdc++.h>

using namespace std;

void agregarLinea(vector<LineaOperacion>& lineas, const Producto& producto, int cantidad, double precioUnitario) {
    for (LineaOperacion& linea : lineas) {
        if (linea.productoId == producto.id) {
            linea.cantidad += cantidad;
            return;
        }
    }
    lineas.push_back({producto.id, producto.nombre, cantidad, precioUnitario, producto.precioCompra});
}

int cantidadEnLineas(const vector<LineaOperacion>& lineas, int productoId) {
    for (const LineaOperacion& linea : lineas) {
        if (linea.productoId == productoId) return linea.cantidad;
    }
    return 0;
}

double calcularTotalLineas(const vector<LineaOperacion>& lineas) {
    double total = 0;
    for (const LineaOperacion& linea : lineas) total += linea.cantidad * linea.precioUnitario;
    return total;
}

void imprimirLineas(const vector<LineaOperacion>& lineas) {
    cout << left << setw(6) << "ID" << setw(26) << "Producto" << right << setw(10) << "Cantidad" << setw(12)
         << "P. unit." << setw(14) << "Subtotal" << "\n"
         << string(68, '-') << "\n";
    for (const LineaOperacion& linea : lineas) {
        cout << left << setw(6) << linea.productoId << setw(26) << linea.nombreProducto.substr(0, 25) << right
             << setw(10) << linea.cantidad << setw(12) << linea.precioUnitario << setw(14)
             << linea.cantidad * linea.precioUnitario << "\n";
    }
    cout << string(68, '-') << "\n"
         << right << setw(54) << "TOTAL: $" << setw(14) << calcularTotalLineas(lineas) << "\n";
}
