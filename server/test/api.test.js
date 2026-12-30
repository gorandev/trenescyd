import assert from 'node:assert/strict';
import { test } from 'node:test';
import { crearApi } from '../src/api.js';
import { credencial, credencialesPosibles } from '../src/credenciales.js';

const json = (status, cuerpo) => new Response(JSON.stringify(cuerpo), { status });
const TOKEN = () => json(200, { token: 'abc' });
const RECHAZO = () => json(403, {});
const TRENES = () => json(200, { results: [] });

// Una API de mentira que contesta, en orden, lo que le pasamos.
function apiFalsa(...respuestas) {
  const pedidos = [];
  const fetch = async (url, { headers }) => {
    pedidos.push({ ruta: url.split('/v1')[1], token: headers.Authorization });
    return respuestas.shift()();
  };
  const ahora = () => new Date('2026-12-31T01:00:00Z'); // 22 h en Argentina
  return { pedirArribos: crearApi({ fetch, ahora }), pedidos };
}

test('la credencial es igual a la de api-trenes', () => {
  assert.deepEqual(credencial('20261230'), {
    username: 'MjAyNjEyMzBzb2ZzZQ==',
    password: 'UdFcCNCp%23VVTcShFbONCp%23rpkNZpmSjQ3I4xGcSBFVwMyZ',
  });
});

test('de 21 a 24 prueba dos fechas; el resto del día, una', () => {
  const dias = (iso) => credencialesPosibles(new Date(iso));
  assert.deepEqual(dias('2026-12-31T01:00:00Z'), [credencial('20261230'), credencial('20261231')]);
  assert.deepEqual(dias('2026-12-30T15:00:00Z'), [credencial('20261230')]);
});

test('mientras la API no pida token, no se autentica', async () => {
  const { pedirArribos, pedidos } = apiFalsa(TRENES);
  assert.deepEqual(await pedirArribos(35), []);
  assert.deepEqual(pedidos, [{ ruta: '/arribos/estacion/35?cantidad=12', token: undefined }]);
});

test('si lo pide, se autentica, reintenta y después reusa el token', async () => {
  const { pedirArribos, pedidos } = apiFalsa(RECHAZO, TOKEN, TRENES, TRENES);
  await pedirArribos(35);
  await pedirArribos(35);
  assert.equal(pedidos[1].ruta, '/auth/authorize');
  assert.deepEqual(pedidos.map((p) => p.token), [undefined, undefined, 'abc', 'abc']);
});

test('si rechaza la primera fecha, prueba la otra', async () => {
  const { pedirArribos } = apiFalsa(RECHAZO, RECHAZO, TOKEN, TRENES);
  assert.deepEqual(await pedirArribos(35), []);
});

test('si también rechaza el token nuevo, es un error y no insiste', async () => {
  const { pedirArribos } = apiFalsa(RECHAZO, TOKEN, RECHAZO);
  await assert.rejects(pedirArribos(35), /HTTP 403/);
});

test('un 200 sin trenes adentro es un error', async () => {
  const { pedirArribos } = apiFalsa(() => json(200, { code: 401 }));
  await assert.rejects(pedirArribos(35), /sin results/);
});