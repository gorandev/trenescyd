import { credencialesPosibles } from './credenciales.js';

const URL_API = 'https://api-servicios.sofse.gob.ar/v1';
const CANTIDAD = 12; // con 4 vinieron 3 trenes del mismo lado
const TIMEOUT_MS = 15_000;

const rechazado = (res) => res.status === 401 || res.status === 403;

// Hoy la API contesta sin token. Si un día lo exige (401 o 403), lo pedimos.
// El token vive solo en memoria: no va al log ni al disco.
export function crearApi({ fetch = globalThis.fetch, ahora = () => new Date() } = {}) {
  let token = null;

  const pedir = (ruta, opciones) =>
    fetch(URL_API + ruta, { ...opciones, signal: AbortSignal.timeout(TIMEOUT_MS) });

  async function renovarToken() {
    token = null;
    for (const credencial of credencialesPosibles(ahora())) {
      const res = await pedir('/auth/authorize', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(credencial),
      });
      const cuerpo = await res.json().catch(() => null);
      if (res.ok && cuerpo?.token) {
        token = cuerpo.token;
        return;
      }
    }
    throw new Error('la API no aceptó la credencial');
  }

  return async function pedirArribos(estacion) {
    const consultar = () =>
      pedir(`/arribos/estacion/${estacion}?cantidad=${CANTIDAD}`, {
        headers: token ? { Authorization: token } : {},
      });

    let res = await consultar();
    if (rechazado(res)) {
      await renovarToken();
      res = await consultar();
    }
    if (!res.ok) throw new Error(`la API respondió HTTP ${res.status}`);

    const cuerpo = await res.json();
    // Un 200 sin lista de trenes es un error disfrazado, no "no hay trenes".
    if (!Array.isArray(cuerpo?.results)) throw new Error('la API respondió sin results');
    return cuerpo.results;
  };
}