"""Muestra el log de la placa desde el arranque. Uso: monitor.py [puerto]"""
import sys
import time

import serial
from serial.tools import list_ports

CH340 = 0x1A86  # fabricante del adaptador USB de la placa

puertos = sys.argv[1:] or [p.device for p in list_ports.comports() if p.vid == CH340]
if len(puertos) != 1:
    sys.exit(f"Esperaba una placa y encontré {len(puertos)}: {puertos}")

with serial.Serial(puertos[0], 115200, timeout=1) as placa:
    # Reinicia la placa para ver el log desde el principio.
    placa.dtr = False
    placa.rts = True
    time.sleep(0.1)
    placa.rts = False
    try:
        while True:
            print(placa.readline().decode(errors="replace"), end="", flush=True)
    except KeyboardInterrupt:
        pass