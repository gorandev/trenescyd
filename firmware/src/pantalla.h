#pragma once
#include <TFT_eSPI.h>
#include "cartel.h"

// Lo que se lee cuando no hay tren y, por lo tanto, no sabemos el destino.
constexpr const char *ROTULO_RETIRO = "Retiro";
constexpr const char *ROTULO_PROVINCIA = "Mitre / Suarez";

// alReves gira la imagen 180 grados, para usar la placa con el enchufe del otro lado.
void iniciarPantalla(TFT_eSPI &tft, bool alReves);
void dibujarRetiro(TFT_eSPI &tft, const Linea &linea);
void dibujarProvincia(TFT_eSPI &tft, const Linea &linea);