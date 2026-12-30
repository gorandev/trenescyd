// La pantalla, en memoria. Usa las fuentes de TFT_eSPI y las mismas cuentas,
// así que el texto cae en el mismo píxel que en la placa.
#pragma once
#include <cassert>
#include "Arduino.h"

#define PROGMEM
struct GFXglyph { uint32_t bitmapOffset; uint8_t width, height, xAdvance; int8_t xOffset, yOffset; };
struct GFXfont { uint8_t *bitmap; GFXglyph *glyph; uint16_t first, last; uint8_t yAdvance; };
#include <Fonts/GFXFF/FreeSans12pt7b.h>
#include <Fonts/GFXFF/FreeSansBold12pt7b.h>
#include <Fonts/GFXFF/FreeSansBold18pt7b.h>
#include <Fonts/Font72rle.c>

constexpr uint16_t TFT_BLACK = 0, TFT_WHITE = 0xFFFF;
enum { TL_DATUM = 0, TR_DATUM = 2, L_BASELINE = 9, R_BASELINE = 11 };

class TFT_eSPI {
public:
  static constexpr int W = 320, H = 240;
  static inline uint16_t pixeles[W * H];
  // La imagen no se gira: la ventana avisa de qué lado quedarían los USB.
  static inline int rotacion = 0;

  void init() {}
  void setRotation(int r) { rotacion = r; }
  void fillScreen(uint16_t c) { fillRect(0, 0, W, H, c); }
  void fillRect(int x, int y, int w, int h, uint16_t c) {
    for (int j = y; j < y + h; j++)
      for (int i = x; i < x + w; i++) pixel(i, j, c);
  }

  void setFreeFont(const GFXfont *f) { fuente = f; }
  void setTextFont(int n) { assert(n == 8); fuente = nullptr; }
  void setTextColor(uint16_t c) { color = c; }
  void setTextDatum(int d) { apoyo = d; }

  int textWidth(const char *s) {
    int ancho = 0;
    for (; *s; s++) {
      if (!fuente) ancho += widtbl_f72[*s - 32];
      else if (const GFXglyph *g = glifo(*s)) ancho += s[1] ? g->xAdvance : g->xOffset + g->width;
    }
    return ancho;
  }

  void drawString(const char *s, int x, int y) {
    // Las FreeSans se apoyan en la línea base; la 8, en el borde de arriba.
    assert(fuente ? apoyo == L_BASELINE || apoyo == R_BASELINE : apoyo == TL_DATUM || apoyo == TR_DATUM);
    if (apoyo == R_BASELINE || apoyo == TR_DATUM) x -= textWidth(s);
    for (; *s; s++) x += fuente ? letra(*s, x, y) : numero(*s, x, y);
  }

private:
  const GFXglyph *glifo(uint8_t c) {
    return c < fuente->first || c > fuente->last ? nullptr : &fuente->glyph[c - fuente->first];
  }
  int letra(char c, int x, int y) {
    const GFXglyph *g = glifo(c);
    if (!g) return 0;
    for (int i = 0; i < g->width * g->height; i++)
      if (fuente->bitmap[g->bitmapOffset + i / 8] & (0x80 >> i % 8))
        pixel(x + g->xOffset + i % g->width, y + g->yOffset + i / g->width, color);
    return g->xAdvance;
  }
  int numero(char c, int x, int y) { // comprimida: bit alto = pintar, resto = cuántos
    constexpr int ALTO = 75;
    const int ancho = widtbl_f72[c - 32];
    const uint8_t *dato = chrtbl_f72[c - 32];
    for (int i = 0; i < ancho * ALTO; dato++)
      for (int n = (*dato & 0x7F) + 1; n--; i++)
        if (*dato & 0x80) pixel(x + i % ancho, y + i / ancho, color);
    return ancho;
  }
  void pixel(int x, int y, uint16_t c) {
    if (x < 0 || y < 0 || x >= W || y >= H) return;
    pixeles[y * W + x] = c;
  }

  const GFXfont *fuente = nullptr;
  uint16_t color = TFT_WHITE;
  int apoyo = TL_DATUM;
};