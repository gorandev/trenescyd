// Prueba de pantalla para una placa nueva. No usa Wi-Fi.
#include <Arduino.h>
#include <TFT_eSPI.h>

static TFT_eSPI tft;

static void dibujar(int rotacion) {
  tft.setRotation(rotacion);
  tft.fillScreen(TFT_BLACK);
  tft.drawRect(0, 0, 320, 240, TFT_WHITE); // el borde se tiene que ver entero

  const struct { uint16_t color; const char *nombre; } barras[] = {
      {TFT_RED, "ROJO"}, {TFT_GREEN, "VERDE"}, {TFT_BLUE, "AZUL"}, {TFT_WHITE, "BLANCO"}};
  tft.setTextColor(TFT_WHITE);
  tft.setTextDatum(TC_DATUM);
  for (int i = 0; i < 4; i++) {
    tft.fillRect(20 + i * 70, 50, 70, 50, barras[i].color);
    tft.drawString(barras[i].nombre, 55 + i * 70, 106, 1);
  }

  tft.setTextDatum(TL_DATUM);
  tft.drawString("ARRIBA IZQUIERDA", 6, 6, 1);
  tft.setTextDatum(TR_DATUM);
  tft.drawString("ARRIBA DERECHA", 314, 6, 1);
  tft.setTextDatum(BL_DATUM);
  tft.drawString("ABAJO IZQUIERDA", 6, 234, 1);
  tft.setTextDatum(BR_DATUM);
  tft.drawString("ABAJO DERECHA", 314, 234, 1);

  tft.setFreeFont(&FreeSansBold18pt7b);
  tft.setTextDatum(MC_DATUM);
  tft.drawString(PANEL_NOMBRE, 160, 155);
  tft.setTextFont(1);
  tft.drawString(rotacion == ROTACION_NORMAL ? "NORMAL" : "AL REVES", 160, 195);
  Serial.printf("Diagnostico %s, rotacion %d\n", PANEL_NOMBRE, rotacion);
}

void setup() {
  Serial.begin(115200);
  tft.init();
}

// Alterna entre las dos posiciones: en ambas el borde y los textos se tienen que ver bien.
void loop() {
  dibujar(ROTACION_NORMAL);
  delay(8000);
  dibujar(ROTACION_AL_REVES);
  delay(8000);
}