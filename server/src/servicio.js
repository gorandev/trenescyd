import http from 'node:http';
import { armarCartel, resumir } from './trenes.js';

const LIMITES = {
  maxEdadS: 180,  // con más de 3 minutos sin respuesta buena: NO HAY DATOS
  maxMinutos: 30, // un tren más lejano que esto: NO HAY DATOS
};

// Reloj que nunca salta, aunque el servidor corrija la hora.
const relojS = () => performance.now() / 1000;

export function crearServicio({ pedirArribos, estacion, reloj = relojS, log = console.log }) {
  let ultima = null; // última respuesta buena: { trenes, desde }
  let estado = null;

  // Solo escribe cuando algo cambia, para no llenar el log.
  function avisar(nuevo) {
    if (nuevo !== estado) log(nuevo);
    estado = nuevo;
  }

  async function actualizar() {
    const desde = reloj(); // desde que pedimos: es el peor caso
    try {
      ultima = { trenes: resumir(await pedirArribos(estacion), estacion), desde };
      avisar('API ok');
    } catch (error) {
      avisar(`API con error: ${error.cause?.code ?? error.message}`);
    }
  }

  function cartel() {
    const edadS = ultima ? reloj() - ultima.desde : 0;
    return armarCartel(ultima?.trenes, { edadS, ...LIMITES });
  }

  const servidor = http.createServer((req, res) => {
    if (req.method !== 'GET' || req.url !== '/trenes') return res.writeHead(404).end();
    const cuerpo = JSON.stringify(cartel());
    res.writeHead(200, {
      'Content-Type': 'application/json',
      'Content-Length': Buffer.byteLength(cuerpo),
    });
    res.end(cuerpo);
  });

  return { actualizar, cartel, servidor };
}