#include <Arduino.h>
#include "cartel.h"
#include "config_local.h" // lo genera tools/config.py desde wifi.local.json
#include "pantalla.h"
#include "red.h"

static constexpr uint32_t PEDIR_CADA_MS = 10000;

static TFT_eSPI tft;
static Cartel cartel;          // última respuesta buena
static uint32_t cartelMs;      // cuándo la pedimos
static Linea enRetiro, enProvincia; // lo que está dibujado

// Redibuja solo lo que cambió, para que no parpadee.
static void actualizarPantalla() {
  const uint32_t pasaronS = (millis() - cartelMs) / 1000;
  // Vencido se borra: millis() vuelve a cero cada 49 días y lo reviviría.
  if (pasaronS >= VENCE_S) cartel = {};

  const Linea retiro = lineaVigente(cartel.retiro, cartel.edadS, pasaronS);
  if (!(retiro == enRetiro)) dibujarRetiro(tft, enRetiro = retiro);

  const Linea provincia = lineaVigente(cartel.provincia, cartel.edadS, pasaronS);
  if (!(provincia == enProvincia)) dibujarProvincia(tft, enProvincia = provincia);
}

// Arduino llama a setup() una vez al arrancar y después a loop() sin parar.
void setup() {
  Serial.begin(115200);
  iniciarPantalla(tft, config::AL_REVES);
  dibujarRetiro(tft, enRetiro); // arranca en NO HAY DATOS
  dibujarProvincia(tft, enProvincia);
  iniciarWifi();
}

void loop() {
  static uint32_t ultimoPedido;
  static bool pidio = false;

  if (atenderWifi() && (!pidio || millis() - ultimoPedido >= PEDIR_CADA_MS)) {
    pidio = true;
    ultimoPedido = millis();
    if (pedirCartel(cartel)) cartelMs = ultimoPedido; // desde el pedido: el peor caso
  }
  actualizarPantalla();
  delay(50);
}