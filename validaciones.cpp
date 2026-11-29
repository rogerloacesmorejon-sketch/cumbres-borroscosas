#include "validaciones.h"
#include <bits/stdc++.h>

using namespace std;

namespace {
    constexpr const char* BLANCOS = " \t\r\n";
}

string recortar(const string& texto) {
    const auto ini = texto.find_first_not_of(BLANCOS);
    if (ini == string::npos) return "";
    const auto fin = texto.find_last_not_of(BLANCOS);
    return texto.substr(ini, fin - ini + 1);
}

string aMinusculas(string texto) {
    transform(texto.begin(), texto.end(), texto.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return texto;
}

// Se sigue leyendo la línea completa con getline para no mezclar cin >> y
// getline. Si se agota la entrada (Ctrl+D o archivo redirigido), se termina
// el programa en lugar de entrar en un ciclo infinito.
string leerLinea(const string& mensaje) {
    cout << mensaje;
    string linea;
    if (!getline(cin, linea)) {
        cout << "\nNo hay mas entrada. Fin del programa.\n";
        exit(0);
    }
    return recortar(linea);
}

string leerTexto(const string& mensaje) {
    string texto;
    do {
        texto = leerLinea(mensaje);
        if (texto.empty())
            cout << "  Este dato es obligatorio y no puede quedar vacio.\n";
    } while (texto.empty());
    return texto;
}

int leerEntero(const string& mensaje, int minimo, int maximo) {
    for (;;) {
        const string linea = leerLinea(mensaje);
        try {
            size_t usados = 0;
            const int valor = stoi(linea, &usados);
            // usados == tamaño rechaza entradas como "12abc" o "3.5"
            if (usados == linea.size() && minimo <= valor && valor <= maximo)
                return valor;
        } catch (const exception&) {
            // texto no numérico o fuera del rango de int: se vuelve a preguntar
        }
        cout << "  Valor invalido. Introduzca un numero entero entre "
             << minimo << " y " << maximo << ".\n";
    }
}

double leerDecimal(const string& mensaje, double minimo, double maximo) {
    for (;;) {
        const string linea = leerLinea(mensaje);
        try {
            size_t usados = 0;
            const double valor = stod(linea, &usados);
            if (usados == linea.size() && isfinite(valor)
                && minimo <= valor && valor <= maximo)
                return valor;
        } catch (const exception&) {
        }
        cout << "  Importe invalido. Introduzca un numero entre " << minimo
             << " y " << maximo
             << " (use punto decimal, p. ej. 12.50).\n";
    }
}

bool confirmar(const string& pregunta) {
    static const set<string> afirmaciones = {"s", "si", "sí"};
    static const set<string> negaciones   = {"n", "no"};

    for (;;) {
        const string respuesta = aMinusculas(leerLinea(pregunta + " (s/n): "));
        if (afirmaciones.count(respuesta)) return true;
        if (negaciones.count(respuesta))   return false;
        cout << "  Responda 's' o 'n'.\n";
    }
}

