#include "red.h"
#include <HTTPClient.h>
#include <WiFi.h>
#include "config_local.h"

static constexpr uint32_t INTENTO_MS = 15000, ESPERA_MS = 30000;

enum class Wifi { Intentando, Esperando, Conectado };
static Wifi estado;
static uint32_t desde;

static void pasarA(Wifi nuevo) {
  estado = nuevo;
  desde = millis();
}

static void conectar() {
  Serial.println("Wi-Fi: conectando");
  WiFi.begin(config::SSID, *config::CLAVE ? config::CLAVE : nullptr);
  pasarA(Wifi::Intentando);
}

void iniciarWifi() {
  WiFi.persistent(false); // no guardar la clave también en la memoria interna
  WiFi.setAutoReconnect(false); // reintentamos nosotros, abajo
  WiFi.mode(WIFI_STA);
  conectar();
}

bool atenderWifi() {
  const uint32_t pasaron = millis() - desde;
  if (estado == Wifi::Esperando) {
    if (pasaron >= ESPERA_MS) conectar();
  } else if (WiFi.status() == WL_CONNECTED) {
    if (estado != Wifi::Conectado) {
      Serial.printf("Wi-Fi: conectado, IP %s\n", WiFi.localIP().toString().c_str());
      pasarA(Wifi::Conectado);
    }
  } else if (estado == Wifi::Conectado || pasaron >= INTENTO_MS) {
    Serial.println("Wi-Fi: sin conexion, reintento en 30 s");
    WiFi.disconnect();
    pasarA(Wifi::Esperando);
  }
  return estado == Wifi::Conectado;
}

bool pedirCartel(Cartel &cartel) {
  HTTPClient http;
  http.setConnectTimeout(3000);
  http.setTimeout(3000);
  if (!http.begin(config::SERVIDOR)) {
    Serial.println("Servidor: direccion invalida");
    return false;
  }
  const int codigo = http.GET(); // negativo si no hubo respuesta
  bool ok = false;
  if (codigo != HTTP_CODE_OK) {
    Serial.printf("Servidor: error %d\n", codigo);
  } else {
    const String cuerpo = http.getString();
    ok = leerCartel(cuerpo.c_str(), cartel);
    Serial.printf("Servidor: %s\n", ok ? cuerpo.c_str() : "respuesta invalida");
  }
  http.end();
  return ok;
}