# Simulador de escritorio: corre src/ tal cual, en una ventana.
# Necesita SDL2 (en Mac: brew install sdl2). Uso: make -B run
LIBS := ../.pio/libdeps/sim
OUT := ../.pio/simulador
SRC := main.cpp ../src/main.cpp ../src/cartel.cpp ../src/pantalla.cpp ../src/red.cpp

run: $(OUT)
	$(OUT)

$(OUT): $(SRC) $(wildcard shim/* ../src/*.h ../include/* ../wifi.local.json) Makefile
	test -d $(LIBS)/TFT_eSPI -a -d $(LIBS)/ArduinoJson || (cd .. && .venv/bin/pio pkg install -e sim)
	python3 ../tools/config.py
	$(CXX) -std=c++17 -O2 -Wall -include ../include/Panel.h -Ishim -I../.pio/generado \
	  -isystem $(LIBS)/TFT_eSPI -isystem $(LIBS)/ArduinoJson/src \
	  `sdl2-config --cflags` $(SRC) -o $@ `sdl2-config --libs` -lcurl

.PHONY: run