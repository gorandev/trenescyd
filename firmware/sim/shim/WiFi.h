// Wi-Fi de mentira: usa la red de la computadora y se corta con la tecla W.
#pragma once
#include "Arduino.h"

namespace sim { extern bool hayWifi; }

enum { WIFI_STA, WL_CONNECTED, WL_DISCONNECTED };

struct WiFiSim {
  void persistent(bool) {}
  void setAutoReconnect(bool) {}
  void mode(int) {}
  void begin(const char *, const char *) { pedido = true; }
  void disconnect() { pedido = false; }
  int status() { return pedido && sim::hayWifi ? WL_CONNECTED : WL_DISCONNECTED; }
  struct IP { String toString() { return "(simulada)"; } };
  IP localIP() { return {}; }
  bool pedido = false;
};
inline WiFiSim WiFi;