# TrenesCYD

Un cartel casero que muestra cuántos minutos faltan para el próximo tren de cada
sentido en una estación de Trenes Argentinos.

- [`server/`](server): consulta la API y publica un JSON mínimo. Corre en Docker.
- [`firmware/`](firmware): el cartel, para una placa ESP32 con pantalla (CYD). Trae simulador.

Empezá por el servidor y después seguí con el firmware.

Está probado en Belgrano R (línea Mitre). La API no es oficial y puede cambiar sin aviso.
Este proyecto no tiene relación con Trenes Argentinos.