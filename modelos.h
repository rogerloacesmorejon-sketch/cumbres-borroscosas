// Tipos de datos y constantes compartidos por todos los módulos.
#ifndef MODELOS_H
#define MODELOS_H

#include <string>
#include <vector>

const int ID_MAXIMO = 99999;
const int CANTIDAD_MAXIMA = 1000000;
const double PRECIO_MINIMO = 0.01;
const double IMPORTE_MAXIMO = 1000000000.0;

struct Producto {
    int id;
    std::string nombre;
    std::string categoria;
    double precioCompra;
    double precioVenta;
    int cantidad;
};

// Entrada o salida de almacén. Se guarda una copia del nombre para que el
// historial siga siendo legible aunque el producto se elimine después.
struct MovimientoInventario {
    int productoId;
    std::string nombreProducto;
    int cantidad;
    std::string tipo;    // "ENTRADA" o "SALIDA"
    std::string motivo;
};

struct Proveedor {
    int id;
    std::string nombre;
    std::string telefono;
    std::string email;
};

struct Cliente {
    int id;
    std::string nombre;
    std::string contacto;  // opcional, puede estar vacío
};

// Una línea de una compra o de una venta. Los precios se copian en el
// momento de la operación: si luego cambia el precio del producto, el
// histórico no se altera.
struct LineaOperacion {
    int productoId;
    std::string nombreProducto;
    int cantidad;
    double precioUnitario;  // precio cobrado (venta) o pagado (compra)
    double costoUnitario;   // precio de compra vigente, para la rentabilidad
};

struct Compra {
    int id;
    int proveedorId;
    std::string nombreProveedor;
    std::vector<LineaOperacion> lineas;
    double total;
};

struct Venta {
    int id;
    int clienteId;  // 0 = venta sin cliente
    std::string nombreCliente;
    std::vector<LineaOperacion> lineas;
    double total;
    bool anulada;
};

struct MovimientoCaja {
    std::string tipo;  // "INGRESO" o "GASTO"
    std::string concepto;
    std::string categoria;
    double importe;
};

// Todo el estado del programa. Vive en memoria y se pasa por referencia a
// cada módulo; al cerrar el programa se pierde.
struct Sistema {
    std::vector<Producto> productos;
    std::vector<MovimientoInventario> movimientos;
    std::vector<Proveedor> proveedores;
    std::vector<Compra> compras;
    std::vector<Cliente> clientes;
    std::vector<Venta> ventas;
    std::vector<MovimientoCaja> caja;
    double cajaInicial = 5000.0;  // la herencia de Heathcliff, en libras
    int umbralBajoInventario = 5;
    int siguienteCompraId = 1;
    int siguienteVentaId = 1;
};

#endif
