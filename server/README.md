# Servidor

Consulta la API de Trenes Argentinos cada 45 segundos, elige el próximo tren de
cada sentido y publica un JSON mínimo para el cartel.

    docker compose up -d --build
    curl http://localhost:8035/trenes

    {"edad":4,"retiro":{"destino":"Retiro","minutos":0},"provincia":{"destino":"J. L. Suarez","minutos":2}}

- `retiro` o `provincia` en `null`: no hay datos para esa línea.
- `minutos`: redondeado para abajo. Más de 30 es `null`.
- `edad`: segundos desde la última respuesta buena de la API. Pasados los 180, todo es `null`.

Sin Docker: `npm start` y `npm test`, con Node 22 o más nuevo. No tiene dependencias.

## Otra estación

    ESTACION=35 docker compose up -d

El número es el `id_estacion` de la API. Se puede buscar con la instancia pública de api-trenes:
`https://ariedro.dev/api-trenes/infraestructura/estaciones?nombre=Belgrano`.

Solo está probado en Belgrano R (línea Mitre). El código asume que el sentido 2 va
a Retiro y el 1 a provincia; en otra línea hay que revisar `src/trenes.js`.

## La API

No es oficial y puede cambiar sin aviso. La autenticación está adaptada de
[api-trenes](https://github.com/ariedro/api-trenes) (WTFPL).