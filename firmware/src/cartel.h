#pragma once
// Qué dice el cartel. Sin pantalla, red ni reloj: se prueba en la computadora.
#include <cstdint>

struct Linea {
  bool hay = false;       // false = NO HAY DATOS
  char destino[24] = "";
  int minutos = 0;

  bool operator==(const Linea &otra) const;
};

struct Cartel {
  uint32_t edadS = 0;     // antigüedad de los datos cuando contestó el servidor
  Linea retiro, provincia;
};

// Más de 3 minutos sin una respuesta buena es NO HAY DATOS. Se corta 10 s antes
// porque un pedido que no contesta puede frenar el programa unos segundos.
constexpr uint32_t VENCE_S = 170;

// Lee el JSON del servidor. Si no es válido devuelve false y no toca `cartel`.
bool leerCartel(const char *json, Cartel &cartel);

// La línea tal como hay que mostrarla `pasaronS` segundos después de pedirla.
Linea lineaVigente(const Linea &linea, uint32_t edadS, uint32_t pasaronS);