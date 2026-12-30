#include "cartel.h"
#include <ArduinoJson.h>
#include <cstring>

bool Linea::operator==(const Linea &otra) const {
  if (!hay || !otra.hay) return hay == otra.hay;
  return minutos == otra.minutos && !strcmp(destino, otra.destino);
}

static Linea leerLinea(JsonVariantConst json) {
  Linea linea;
  const char *destino = json["destino"];
  if (!destino || !*destino || !json["minutos"].is<int>()) return linea;
  const int minutos = json["minutos"];
  if (minutos < 0 || minutos > 99) return linea;
  strncpy(linea.destino, destino, sizeof linea.destino - 1);
  linea.minutos = minutos;
  linea.hay = true;
  return linea;
}

bool leerCartel(const char *json, Cartel &cartel) {
  JsonDocument doc;
  if (deserializeJson(doc, json)) return false;
  // edad puede ser null (el servidor no tiene datos), pero tiene que estar.
  if (doc["edad"].isUnbound()) return false;

  Cartel nuevo;
  if (doc["edad"].is<uint32_t>()) {
    nuevo.edadS = doc["edad"];
    nuevo.retiro = leerLinea(doc["retiro"]);
    nuevo.provincia = leerLinea(doc["provincia"]);
  }
  cartel = nuevo;
  return true;
}

Linea lineaVigente(const Linea &linea, uint32_t edadS, uint32_t pasaronS) {
  if (!linea.hay || edadS >= VENCE_S || pasaronS >= VENCE_S - edadS) return {};
  Linea vigente = linea;
  vigente.minutos -= pasaronS / 60; // si el servidor calla, seguimos descontando
  if (vigente.minutos < 0) return {}; // ese tren ya pasó
  return vigente;
}