// productos.cpp
#include "productos.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>

#include "inventario.h"
#include "menu.h"
#include "validaciones.h"

using namespace std;

// ---------------- Utilidades internas ----------------

// Devuelve la posición del producto con el ID dado, o -1 si no existe.
int buscarIndiceProducto(const Sistema& sistema, int id) {
    auto iterador = find_if(sistema.productos.begin(), sistema.productos.end(),
                            [id](const Producto& candidato) { return candidato.id == id; });
    if (iterador == sistema.productos.end()) return -1;
    return static_cast<int>(distance(sistema.productos.begin(), iterador));
}

// Pide un ID por teclado y devuelve el índice; -1 si el producto no existe.
int seleccionarProducto(const Sistema& sistema) {
    if (sistema.productos.empty()) {
        cout << "  No hay productos registrados.\n";
        return -1;
    }
    int idElegido = leerEntero("ID del producto: ", 1, ID_MAXIMO);
    int pos = buscarIndiceProducto(sistema, idElegido);
    if (pos == -1) {
        cout << "  No existe ningún producto con el ID " << idElegido << ".\n";
    }
    return pos;
}

// Tabla reutilizable para listar, buscar y filtrar (RF-06, RF-07, RF-11).
void imprimirTablaProductos(const vector<Producto>& lista) {
    if (lista.empty()) {
        cout << "  No hay productos que mostrar.\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(24) << "Nombre" << setw(22) << "Categoria" << right
         << setw(12) << "P. compra" << setw(12) << "P. venta" << setw(9) << "Stock" << "\n"
         << string(85, '-') << "\n";

    for (size_t pos = 0; pos < lista.size(); ++pos) {
        const Producto& prod = lista[pos];
        cout << left << setw(6) << prod.id << setw(24) << prod.nombre.substr(0, 23) << setw(22)
             << prod.categoria.substr(0, 21) << right << setw(12) << prod.precioCompra << setw(12)
             << prod.precioVenta << setw(9) << prod.cantidad << "\n";
    }
}

// Aviso de coherencia: precio de venta menor que el de compra.
static void avisarSiHayPerdida(const Producto& prod) {
    if (prod.precioVenta < prod.precioCompra) {
        cout << "  Aviso: el precio de venta es menor que el de compra; cada venta dará pérdidas.\n";
    }
}

// Registra el movimiento de apertura si el producto nace con stock.
static void registrarStockInicial(Sistema& sistema, const Producto& prod) {
    if (prod.cantidad > 0) {
        registrarMovimiento(sistema, prod, prod.cantidad, "ENTRADA", "Inventario inicial");
    }
}

// Inserción usada por este y otros módulos.
void agregarProducto(Sistema& sistema, const Producto& producto) {
    sistema.productos.push_back(producto);
    registrarStockInicial(sistema, producto);
}

// ---------------- Operaciones del catálogo ----------------

// RF-05 y RF-10
void registrarProducto(Sistema& sistema) {
    cout << "\n--- Registrar producto ---\n";
    int nuevoId = leerEntero("ID (1-99999): ", 1, ID_MAXIMO);
    if (buscarIndiceProducto(sistema, nuevoId) != -1) {
        cout << "  Ya existe un producto con el ID " << nuevoId << ". Registro cancelado.\n";
        return;
    }
    Producto nuevo;
    nuevo.id           = nuevoId;
    nuevo.nombre       = leerTexto("Nombre: ");
    nuevo.categoria    = leerTexto("Categoría: ");
    nuevo.precioCompra = leerDecimal("Precio de compra: £", PRECIO_MINIMO, IMPORTE_MAXIMO);
    nuevo.precioVenta  = leerDecimal("Precio de venta: £", PRECIO_MINIMO, IMPORTE_MAXIMO);
    nuevo.cantidad     = leerEntero("Cantidad inicial: ", 0, CANTIDAD_MAXIMA);
    avisarSiHayPerdida(nuevo);
    agregarProducto(sistema, nuevo);
    cout << "  Producto \"" << nuevo.nombre << "\" registrado correctamente.\n";
}

// RF-06
static bool compararPorId(const Producto& a, const Producto& b) { return a.id < b.id; }
    void listarProductos(const Sistema& sistema) {
    vector<Producto> ordenados = sistema.productos;
    sort(ordenados.begin(), ordenados.end(), compararPorId);
    cout << "\n--- Catálogo: " << ordenados.size() << " producto(s), ordenados por ID ---\n";
    imprimirTablaProductos(ordenados);
}

// RF-07
static vector<Producto> coincidenciasPorNombre(const Sistema& sistema, const string& patron) {
    vector<Producto> salida;
    for (size_t k = 0; k < sistema.productos.size(); ++k) {
        const Producto& prod = sistema.productos[k];
        if (aMinusculas(prod.nombre).find(patron) != string::npos) {
            salida.push_back(prod);
        }
    }
    return salida;
}

void buscarProducto(const Sistema& sistema) {
    if (sistema.productos.empty()) {
        cout << "  No hay productos registrados.\n";
        return;
    }
    int modo = elegirOpcion("BUSCAR PRODUCTO", {"Por ID", "Por nombre (o parte del nombre)"});
    if (modo == 1) {
        int pos = seleccionarProducto(sistema);
        if (pos != -1) imprimirTablaProductos({sistema.productos[pos]});
    } else if (modo == 2) {
        string patron = aMinusculas(leerTexto("Texto a buscar: "));
        vector<Producto> encontrados = coincidenciasPorNombre(sistema, patron);
        if (encontrados.empty()) {
            cout << "  Ningún producto contiene \"" << patron << "\" en su nombre.\n";
        } else {
            imprimirTablaProductos(encontrados);
        }
    }
}

// RF-08
void modificarProducto(Sistema& sistema) {
    int pos = seleccionarProducto(sistema);
    if (pos == -1) return;
    Producto& prod = sistema.productos[pos];
    imprimirTablaProductos({prod});
    // El ID no es un campo editable (RF-08).
    int campo = elegirOpcion("¿QUÉ DESEA MODIFICAR?",
                             {"Nombre", "Categoría", "Precio de compra", "Precio de venta"},
                             "Cancelar");
    switch (campo) {
        case 0: cout << "  Modificación cancelada.\n"; return;
        case 1: prod.nombre       = leerTexto("Nuevo nombre: "); break;
        case 2: prod.categoria    = leerTexto("Nueva categoría: "); break;
        case 3: prod.precioCompra = leerDecimal("Nuevo precio de compra: £", PRECIO_MINIMO, IMPORTE_MAXIMO); break;
        case 4: prod.precioVenta  = leerDecimal("Nuevo precio de venta: £", PRECIO_MINIMO, IMPORTE_MAXIMO); break;
    }
    avisarSiHayPerdida(prod);
    cout << "  Producto actualizado:\n";
    imprimirTablaProductos({prod});
}

// RF-09
void eliminarProducto(Sistema& sistema) {
    int pos = seleccionarProducto(sistema);
    if (pos == -1) return;
    const Producto& prod = sistema.productos[pos];
    imprimirTablaProductos({prod});
    if (prod.cantidad > 0) {
        cout << "  Aviso: todavía quedan " << prod.cantidad << " unidades en el almacén.\n";
    }
    if (!confirmar("¿Seguro que desea eliminar este producto?")) {
        cout << "  Eliminación cancelada.\n";
        return;
    }
    string nombreEliminado = prod.nombre;
    sistema.productos.erase(sistema.productos.begin() + pos);
    cout << "  Producto \"" << nombreEliminado
         << "\" eliminado. Las compras, ventas y movimientos ya registrados se conservan.\n";
}

// RF-11
static vector<string> categoriasUnicas(const Sistema& sistema) {
    vector<string> lista;
    for (size_t k = 0; k < sistema.productos.size(); ++k) {
        const string& cat = sistema.productos[k].categoria;
        if (find(lista.begin(), lista.end(), cat) == lista.end()) lista.push_back(cat);
    }
    return lista;
}

static vector<Producto> filtrarPorCategoria(const Sistema& sistema) {
    vector<string> disponibles = categoriasUnicas(sistema);
    cout << "Categorías existentes:";
    for (size_t k = 0; k < disponibles.size(); ++k) cout << " [" << disponibles[k] << "]";
    cout << "\n";
    string buscada = aMinusculas(leerTexto("Categoría: "));
    vector<Producto> salida;
    for (size_t k = 0; k < sistema.productos.size(); ++k) {
        if (aMinusculas(sistema.productos[k].categoria) == buscada) {
            salida.push_back(sistema.productos[k]);
        }
    }
    return salida;
}

static vector<Producto> filtrarPorRangoPrecio(const Sistema& sistema) {
    double piso  = leerDecimal("Precio mínimo: £", 0, IMPORTE_MAXIMO);
    double techo = leerDecimal("Precio máximo: £", piso, IMPORTE_MAXIMO);
    vector<Producto> salida;
    for (size_t k = 0; k < sistema.productos.size(); ++k) {
        const Producto& prod = sistema.productos[k];
        if (prod.precioVenta >= piso && prod.precioVenta <= techo) salida.push_back(prod);
    }
    return salida;
}

void filtrarProductos(const Sistema& sistema) {
    if (sistema.productos.empty()) {
        cout << "  No hay productos registrados.\n";
        return;
    }
    int modo = elegirOpcion("FILTRAR CATÁLOGO", {"Por categoría", "Por rango de precio de venta"});
    vector<Producto> resultado;
    if (modo == 1) {
        resultado = filtrarPorCategoria(sistema);
    } else if (modo == 2) {
        resultado = filtrarPorRangoPrecio(sistema);
    } else {
        return;
    }
    if (resultado.empty()) {
        cout << "  Ningún producto cumple el criterio.\n";
    } else {
        imprimirTablaProductos(resultado);
    }
}

// ---------------- Submenú del módulo ----------------
void menuProductos(Sistema& sistema) {
    while (true) {
        int opcion = elegirOpcion("PRODUCTOS", {"Registrar producto", "Listar productos",
                                                "Buscar producto", "Modificar producto",
                                                "Eliminar producto", "Filtrar catálogo"});
        if (opcion == 0) return;
        switch (opcion) {
            case 1: registrarProducto(sistema);  break;
            case 2: listarProductos(sistema);    break;
            case 3: buscarProducto(sistema);     break;
            case 4: modificarProducto(sistema);  break;
            case 5: eliminarProducto(sistema);   break;
            case 6: filtrarProductos(sistema);   break;
        }
    }
}
