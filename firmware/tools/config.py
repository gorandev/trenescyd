"""Pasa wifi.local.json a un .h que se incluye al compilar.

Lo corren PlatformIO y el simulador antes de compilar. El .h queda en .pio, fuera de git.
"""
import json
import sys
from pathlib import Path


def literal(texto):
    # Cada byte en octal: así no molestan comillas, barras ni acentos.
    return '"' + "".join("\\%03o" % byte for byte in texto.encode()) + '"'


def generar(origen):
    if not origen.exists():
        raise ValueError("no existe. Copiá wifi.example.json con ese nombre y completalo")
    try:
        datos = json.loads(origen.read_text(encoding="utf-8"))
    except json.JSONDecodeError as error:
        raise ValueError(f"JSON inválido en la línea {error.lineno}") from None

    claves = ("ssid", "password", "servidor")
    if not isinstance(datos, dict) or not all(isinstance(datos.get(c), str) for c in claves):
        raise ValueError("tiene que tener ssid, password y servidor, los tres entre comillas")
    if not 1 <= len(datos["ssid"].encode()) <= 32:
        raise ValueError("ssid tiene que tener entre 1 y 32 caracteres")
    if datos["password"] and not 8 <= len(datos["password"].encode()) <= 64:
        raise ValueError("password tiene que tener entre 8 y 64 caracteres, o estar vacía")
    if not datos["servidor"].startswith("http://"):
        raise ValueError("servidor tiene que empezar con http://")

    al_reves = datos.get("al_reves", False)
    if not isinstance(al_reves, bool):
        raise ValueError("al_reves tiene que ser true o false, sin comillas")

    return "\n".join([
        "#pragma once",
        "namespace config {",
        f"constexpr const char *SSID = {literal(datos['ssid'])};",
        f"constexpr const char *CLAVE = {literal(datos['password'])};",
        f"constexpr const char *SERVIDOR = {literal(datos['servidor'])};",
        f"constexpr bool AL_REVES = {str(al_reves).lower()};",
        "}",
        "",
    ])


def escribir(raiz):
    destino = raiz / ".pio" / "generado" / "config_local.h"
    try:
        contenido = generar(raiz / "wifi.local.json")
    except ValueError as error:
        sys.exit(f"wifi.local.json: {error}")
    destino.parent.mkdir(parents=True, exist_ok=True)
    if not destino.exists() or destino.read_text() != contenido:
        destino.write_text(contenido)
    return destino.parent


if "Import" in globals():  # lo corre PlatformIO
    Import("env")
    env.Append(CPPPATH=[str(escribir(Path(env.subst("$PROJECT_DIR"))))])
else:  # lo corre el simulador
    escribir(Path(__file__).resolve().parent.parent)