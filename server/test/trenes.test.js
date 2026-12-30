import assert from 'node:assert/strict';
import { test } from 'node:test';
import { armarCartel, resumir } from '../src/trenes.js';

const tren = (sentido, segundos, nombre, extra = {}) => ({
  arribo: { segundos },
  servicio: {
    sentido,
    cancelacion: null,
    hasta: { estacion: { nombre, idElemento: 1 } },
    ramal: { cabeceraFinal: { nombre: 'J.L. Suárez' } }, // la trampa
    ...extra,
  },
});
const aRetiro = (segundos, extra) => tren(2, segundos, 'Retiro (LGM)', extra);

const cartel = (results, edadS = 0) =>
  armarCartel(resumir(results, 35), { edadS, maxEdadS: 180, maxMinutos: 30 });
const SIN_DATOS = { edad: null, retiro: null, provincia: null };

test('elige el próximo de cada sentido, aunque vengan desordenados', () => {
  const results = [tren(1, 1500, 'Mitre'), aRetiro(900), tren(1, 725, 'J.L. Suárez'), aRetiro(301)];
  assert.deepEqual(cartel(results), {
    edad: 0,
    retiro: { destino: 'Retiro', minutos: 5 },
    provincia: { destino: 'J. L. Suarez', minutos: 12 },
  });
});

test('dice Mitre si ese viene primero', () => {
  const results = [tren(1, 700, 'J. L. Suarez'), tren(1, 200, 'Mitre')];
  assert.deepEqual(cartel(results).provincia, { destino: 'Mitre', minutos: 3 });
});

test('saltea cancelados y trenes que terminan acá', () => {
  const terminaAca = { hasta: { estacion: { nombre: 'Belgrano R', idElemento: 35 } } };
  const results = [aRetiro(60, { cancelacion: {} }), aRetiro(120, terminaAca), aRetiro(600)];
  assert.equal(cartel(results).retiro.minutos, 10);
});

test('si falta un sentido, falta solo esa línea', () => {
  const c = cartel([tren(1, 60, 'Mitre')]);
  assert.equal(c.retiro, null);
  assert.equal(c.provincia.minutos, 1);
});

test('30 minutos entra; un segundo más, no', () => {
  assert.equal(cartel([aRetiro(1800)]).retiro.minutos, 30);
  assert.equal(cartel([aRetiro(1801)]).retiro, null);
});

test('redondea para abajo', () => {
  assert.equal(cartel([aRetiro(119)]).retiro.minutos, 1);
  assert.equal(cartel([aRetiro(59)]).retiro.minutos, 0);
});

test('descuenta la edad y pasa al siguiente tren', () => {
  const results = [aRetiro(10), aRetiro(600)];
  assert.equal(cartel(results, 40).retiro.minutos, 0);
  assert.equal(cartel(results, 41).retiro.minutos, 9);
});

test('con más de 3 minutos de edad, o sin respuesta, no hay datos', () => {
  assert.notEqual(cartel([aRetiro(900)], 180).retiro, null);
  assert.deepEqual(cartel([aRetiro(900)], 181), SIN_DATOS);
  assert.deepEqual(armarCartel(null, { edadS: 0, maxEdadS: 180, maxMinutos: 30 }), SIN_DATOS);
});