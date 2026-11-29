// Lectura de datos desde teclado con validación (RF-03, RF-45).
#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include <string>

std::string recortar(const std::string& texto);
std::string aMinusculas(std::string texto);

// Todas repiten la pregunta hasta recibir un valor válido.
std::string leerLinea(const std::string& mensaje);
std::string leerTexto(const std::string& mensaje);  // no admite texto vacío
int leerEntero(const std::string& mensaje, int minimo, int maximo);
double leerDecimal(const std::string& mensaje, double minimo, double maximo);
bool confirmar(const std::string& pregunta);

#endif
