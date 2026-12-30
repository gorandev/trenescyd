// Qué dice el cartel. Funciones puras: sin red ni reloj.

const HACIA_PROVINCIA = 1; // Mitre o J. L. Suarez
const HACIA_RETIRO = 2;
const GRACIA_S = 30; // un tren en 0 se sigue mostrando este ratito

// Redondeo para abajo: el último minuto es 0.
const aMinutos = (segundos) => Math.max(0, Math.floor(segundos / 60));

export function nombreCorto(nombre) {
  const limpio = nombre
    .normalize('NFD').replace(/\p{M}/gu, '') // sin acentos
    .replace(/\(.*?\)/g, '')                 // "Retiro (LGM)" -> "Retiro"
    .trim();
  if (/suarez/i.test(limpio)) return 'J. L. Suarez';
  if (/mitre/i.test(limpio)) return 'Mitre';
  return limpio;
}

// De los 100 KB de la API a lo poco que usamos.
export function resumir(results, estacion) {
  const trenes = [];
  for (const { arribo, servicio } of results) {
    const segundos = arribo?.segundos;
    const hasta = servicio?.hasta?.estacion; // no usar ramal.cabeceraFinal
    if (!Number.isFinite(segundos) || !hasta?.nombre) continue;
    if (servicio.cancelacion != null) continue;
    if (hasta.idElemento === estacion) continue; // termina acá
    trenes.push({ sentido: servicio.sentido, segundos, destino: nombreCorto(hasta.nombre) });
  }
  return trenes;
}

function proximo(trenes, sentido, edadS, maxMinutos) {
  const [tren] = trenes
    .filter((t) => t.sentido === sentido)
    .map((t) => ({ destino: t.destino, faltan: t.segundos - edadS }))
    .filter((t) => t.faltan >= -GRACIA_S)
    .sort((a, b) => a.faltan - b.faltan);
  if (!tren || tren.faltan > maxMinutos * 60) return null;
  return { destino: tren.destino, minutos: aMinutos(tren.faltan) };
}

// edadS: segundos desde la última respuesta buena. null = NO HAY DATOS.
export function armarCartel(trenes, { edadS, maxEdadS, maxMinutos }) {
  if (!trenes || edadS > maxEdadS) return { edad: null, retiro: null, provincia: null };
  return {
    edad: Math.floor(edadS),
    retiro: proximo(trenes, HACIA_RETIRO, edadS, maxMinutos),
    provincia: proximo(trenes, HACIA_PROVINCIA, edadS, maxMinutos),
  };
}