import assert from 'node:assert/strict';
import { once } from 'node:events';
import { test } from 'node:test';
import { crearServicio } from '../src/servicio.js';

const SIN_DATOS = { edad: null, retiro: null, provincia: null };
const A_RETIRO = {
  arribo: { segundos: 900 },
  servicio: { sentido: 2, cancelacion: null, hasta: { estacion: { nombre: 'Retiro (LGM)' } } },
};

// Un servicio con reloj y API manejados a mano.
function montar() {
  const m = { ahora: 1000, log: [], api: async () => [A_RETIRO] };
  m.servicio = crearServicio({
    pedirArribos: () => m.api(),
    estacion: 35,
    reloj: () => m.ahora,
    log: (linea) => m.log.push(linea),
  });
  return m;
}
const caida = async () => { throw new Error('caída'); };

test('antes de la primera respuesta no hay datos', () => {
  assert.deepEqual(montar().servicio.cartel(), SIN_DATOS);
});

test('API caída: descuenta hasta los 3 minutos, después no hay datos, y se recupera', async () => {
  const m = montar();
  const { actualizar, cartel } = m.servicio;
  await actualizar();
  const sana = m.api;
  m.api = caida;

  m.ahora += 180;
  await actualizar();
  assert.deepEqual(cartel(), { edad: 180, retiro: { destino: 'Retiro', minutos: 12 }, provincia: null });
  m.ahora += 1;
  assert.deepEqual(cartel(), SIN_DATOS);

  m.api = sana;
  await actualizar();
  assert.equal(cartel().retiro.minutos, 15);
});

test('una respuesta lenta nace con edad', async () => {
  const m = montar();
  m.api = async () => { m.ahora += 14; return [A_RETIRO]; };
  await m.servicio.actualizar();
  assert.equal(m.servicio.cartel().edad, 14);
});

test('no repite el mismo error en el log', async () => {
  const m = montar();
  m.api = caida;
  await m.servicio.actualizar();
  await m.servicio.actualizar();
  assert.deepEqual(m.log, ['API con error: caída']);
});

test('GET /trenes da el JSON; cualquier otra cosa, 404', async (t) => {
  const { actualizar, servidor } = montar().servicio;
  t.after(() => servidor.close());
  await actualizar();
  servidor.listen(0, '127.0.0.1');
  await once(servidor, 'listening');
  const base = `http://127.0.0.1:${servidor.address().port}`;

  const res = await fetch(`${base}/trenes`);
  assert.deepEqual(await res.json(), { edad: 0, retiro: { destino: 'Retiro', minutos: 15 }, provincia: null });
  assert.equal((await fetch(`${base}/otra`)).status, 404);
});