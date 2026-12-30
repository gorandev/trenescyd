#pragma once
#include "cartel.h"

void iniciarWifi();
// Reintenta si se cortó. No frena el programa. Devuelve si hay conexión.
bool atenderWifi();
// Pide el cartel al servidor. Si algo falla devuelve false y no toca `cartel`.
bool pedirCartel(Cartel &cartel);