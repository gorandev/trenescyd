#pragma once
// Configuración de TFT_eSPI. Se incluye con -include para no tocar la librería.
// Valores probados con SegmentCrew (MIT): https://github.com/pcupit/SegmentCrew
#define USER_SETUP_LOADED
#ifdef PANEL_ILI9341
#define ILI9341_DRIVER
#define PANEL_NOMBRE "ILI9341"
#else
#define ST7789_DRIVER
#define TFT_WIDTH 240
#define TFT_HEIGHT 320
#define PANEL_NOMBRE "ST7789"
#endif
// Las dos rotaciones apaisadas, 320x240.
#define ROTACION_NORMAL 1
#define ROTACION_AL_REVES 3
#define TFT_RGB_ORDER TFT_BGR
#define TFT_INVERSION_OFF
#define TFT_SCLK 14
#define TFT_MOSI 13
#define TFT_MISO 12
#define TFT_CS 15
#define TFT_DC 2
#define TFT_RST -1
#define TFT_BL 21
#define TFT_BACKLIGHT_ON HIGH
#define USE_HSPI_PORT
#define SPI_FREQUENCY 27000000
#define DISABLE_ALL_LIBRARY_WARNINGS

#define LOAD_GLCD
#define LOAD_FONT8 // los números grandes
#define LOAD_GFXFF // FreeSans