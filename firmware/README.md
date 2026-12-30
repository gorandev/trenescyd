# Firmware

El cartel para una placa ESP32-2432S028 ("CYD" de 2,8", 320x240). Se conecta al
Wi-Fi, le pide el JSON al [servidor](../server) cada 10 segundos y lo dibuja.
Con casi 3 minutos sin datos nuevos muestra NO HAY DATOS.

## Preparar

    python3 -m venv .venv
    .venv/bin/pip install platformio==6.2.0
    cp wifi.example.json wifi.local.json

Completá `wifi.local.json`. Git lo ignora, pero la clave queda adentro del
firmware compilado: no compartas los `.bin` ni los `.elf`.

- `ssid` y `password`: tu Wi-Fi, de 2,4 GHz.
- `servidor`: la dirección completa, terminada en `/trenes`. Usá la IP, no `localhost`.
- `al_reves`: con `false` los conectores USB quedan a la derecha; con `true`, a la izquierda.

Es configuración de compilación: si la cambiás, volvé a cargar la placa.

## Probar sin placa

    .venv/bin/pio test -e native
    make -C sim -B run

El simulador necesita SDL2 (en Mac, `brew install sdl2`) y el servidor andando.
Teclas: `E` ejemplos, `W` corta el Wi-Fi, `F` tiempo x10, `Q` salir.

## Cargar la placa

El mismo modelo se vende con dos controladores de pantalla. Primero cargá el
diagnóstico, que borra lo que la placa traía:

    .venv/bin/pio run -e diagnostico -t upload

Se tienen que ver los cuatro colores con su nombre, el borde entero y los textos
derechos. Cada 8 segundos gira 180 grados. Si se ve como un televisor mal
sintonizado, probá con `-e diagnostico_ili9341`.

Si anda el primero, cargá el cartel y mirá el log:

    .venv/bin/pio run -e cyd -t upload
    .venv/bin/python tools/monitor.py

Si tu placa es ILI9341, agregá antes esta línea a `[env:cyd]` en `platformio.ini`.
El cartel no está probado en esa variante:

    build_flags = ${placa.build_flags} -DPANEL_ILI9341

Si la computadora no encuentra la placa, probá con un cable USB-A a USB-C: con
uno USB-C a USB-C no anduvo.

## Otra estación

La estación se elige en el servidor. Acá solo hay que cambiar los dos rótulos de
`src/pantalla.h`, que se ven cuando no hay datos.