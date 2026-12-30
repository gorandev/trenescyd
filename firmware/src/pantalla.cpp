#include "pantalla.h"

// La pantalla mide 320x240: dos bloques de 119 y una raya de 2 en el medio.
static constexpr int ANCHO = 320, ALTO_BLOQUE = 119, RAYA = 2;
static constexpr int IZQ = 6, DER = 314;

// Color de 16 bits: 5 de rojo, 6 de verde, 5 de azul.
static constexpr uint16_t rgb(int r, int g, int b) {
  return (r >> 3) << 11 | (g >> 2) << 5 | b >> 3;
}
static constexpr uint16_t AMBAR = rgb(255, 176, 0), AMBAR_SUAVE = rgb(210, 150, 40),
                          AMBAR_RAYA = rgb(70, 50, 0), GRIS = rgb(150, 150, 150);

static void texto(TFT_eSPI &tft, const char *s, int x, int y, const GFXfont &fuente,
                  uint16_t color, uint8_t apoyo = L_BASELINE) {
  tft.setFreeFont(&fuente);
  tft.setTextColor(color); // sin color de fondo: no tapa lo que tiene al lado
  tft.setTextDatum(apoyo); // y es la línea donde apoya el texto
  tft.drawString(s, x, y);
}

static void dibujarBloque(TFT_eSPI &tft, int y, const char *rotulo, const Linea &linea) {
  tft.fillRect(0, y, ANCHO, ALTO_BLOQUE, TFT_BLACK);

  const char *destino = linea.hay ? linea.destino : rotulo;
  constexpr int X_DESTINO = 115; // justo después de "Proximo a"
  texto(tft, "Proximo a", IZQ, y + 31, FreeSans12pt7b, AMBAR_SUAVE);
  tft.setFreeFont(&FreeSansBold18pt7b);
  const bool entra = X_DESTINO + tft.textWidth(destino) <= DER;
  texto(tft, destino, X_DESTINO, y + 31, entra ? FreeSansBold18pt7b : FreeSansBold12pt7b, AMBAR);

  if (!linea.hay) {
    texto(tft, "NO HAY DATOS", IZQ, y + 88, FreeSansBold18pt7b, GRIS);
    return;
  }

  texto(tft, "min", DER, y + 111, FreeSansBold18pt7b, AMBAR, R_BASELINE);
  const int finNumero = DER - tft.textWidth("min") - 10;
  char minutos[4];
  snprintf(minutos, sizeof minutos, "%d", linea.minutos);
  tft.setTextFont(8); // solo trae números, de 75 píxeles de alto
  tft.setTextColor(TFT_WHITE);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(minutos, finNumero, y + 39);
}

void iniciarPantalla(TFT_eSPI &tft, bool alReves) {
  tft.init(); // también prende la luz
  tft.setRotation(alReves ? ROTACION_AL_REVES : ROTACION_NORMAL);
  tft.fillScreen(TFT_BLACK);
  tft.fillRect(0, ALTO_BLOQUE, ANCHO, RAYA, AMBAR_RAYA);
}

void dibujarRetiro(TFT_eSPI &tft, const Linea &linea) {
  dibujarBloque(tft, 0, ROTULO_RETIRO, linea);
}

void dibujarProvincia(TFT_eSPI &tft, const Linea &linea) {
  dibujarBloque(tft, ALTO_BLOQUE + RAYA, ROTULO_PROVINCIA, linea);
}