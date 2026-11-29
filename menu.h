#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

#include "modelos.h"
using namespace std;

int elegirOpcion(const string& titulo, const vector<string>& opciones,
                 const string& textoCero = "Volver");

void mostrarBienvenida();
void ejecutarMenuPrincipal(Sistema& sistema);
void menuAdministracion(Sistema& sistema);

#endif
