// Ventana y teclado del simulador. El cartel es el de src/, sin cambios.
#include <SDL.h>
#include <TFT_eSPI.h>

void setup();
void loop();

namespace sim {
bool hayWifi = true;
const char *ejemplo = nullptr;
}

static const char *EJEMPLOS[] = {
    nullptr, // el servidor de verdad
    R"({"edad":0,"retiro":{"destino":"Retiro","minutos":5},"provincia":{"destino":"J. L. Suarez","minutos":12}})",
    R"({"edad":0,"retiro":{"destino":"Retiro","minutos":0},"provincia":{"destino":"Mitre","minutos":28}})",
    R"({"edad":0,"retiro":{"destino":"Retiro","minutos":5},"provincia":null})",
    R"({"edad":null,"retiro":null,"provincia":null})",
};
static constexpr int CANTIDAD = sizeof EJEMPLOS / sizeof *EJEMPLOS;

static SDL_Window *ventana;
static SDL_Renderer *render;
static SDL_Texture *textura;
static int numeroEjemplo = 0, velocidad = 1;

uint32_t millis() {
  static uint32_t antes = SDL_GetTicks(), reloj = 0;
  const uint32_t ahora = SDL_GetTicks();
  reloj += (ahora - antes) * velocidad;
  antes = ahora;
  return reloj;
}

static void titulo() {
  String t = "TrenesCYD";
  t += TFT_eSPI::rotacion == ROTACION_AL_REVES ? " (USB a la izquierda)" : " (USB a la derecha)";
  if (numeroEjemplo) t += " [ejemplo " + std::to_string(numeroEjemplo) + "]";
  if (!sim::hayWifi) t += " [sin Wi-Fi]";
  if (velocidad > 1) t += " [x10]";
  SDL_SetWindowTitle(ventana, t.c_str());
}

static void tecla(SDL_Keycode k) {
  if (k == SDLK_q || k == SDLK_ESCAPE) exit(0);
  if (k == SDLK_w) sim::hayWifi = !sim::hayWifi;
  if (k == SDLK_f) {
    millis(); // cierra la cuenta a la velocidad anterior
    velocidad = velocidad == 1 ? 10 : 1;
  }
  if (k == SDLK_e) {
    numeroEjemplo = (numeroEjemplo + 1) % CANTIDAD;
    sim::ejemplo = EJEMPLOS[numeroEjemplo];
  }
  titulo();
}

static void mostrar() {
  SDL_UpdateTexture(textura, nullptr, TFT_eSPI::pixeles, TFT_eSPI::W * 2);
  SDL_RenderClear(render);
  SDL_RenderCopy(render, textura, nullptr, nullptr);
  SDL_RenderPresent(render);
}

// El cartel llama a delay() en cada vuelta: ahí atendemos la ventana.
void delay(uint32_t ms) {
  const uint32_t desde = millis();
  do {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) exit(0);
      if (e.type == SDL_KEYDOWN && !e.key.repeat) tecla(e.key.keysym.sym);
    }
    mostrar();
    SDL_Delay(5);
  } while (millis() - desde < ms);
}

int main(int, char **) {
  setvbuf(stdout, nullptr, _IOLBF, 0); // para que Sublime muestre el log al momento
  puts("Teclas: E = ejemplos, W = corta el Wi-Fi, F = tiempo x10, Q = salir");
  if (SDL_Init(SDL_INIT_VIDEO)) return puts(SDL_GetError()), 1;
  ventana = SDL_CreateWindow("", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                             TFT_eSPI::W * 2, TFT_eSPI::H * 2, SDL_WINDOW_ALLOW_HIGHDPI);
  render = SDL_CreateRenderer(ventana, -1, SDL_RENDERER_PRESENTVSYNC);
  textura = SDL_CreateTexture(render, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING,
                              TFT_eSPI::W, TFT_eSPI::H);
  setup();
  titulo();
  for (;;) loop();
}