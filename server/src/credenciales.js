// Credencial de la app oficial: se arma con la fecha y cambia todos los días.
// Adaptado de https://github.com/ariedro/api-trenes (licencia WTFPL).
const CIFRADO = [
  ['a', '#t', '#j'],
  ['e', '#x', '#p'],
  ['i', '#f', '#w'],
  ['o', '#l', '#8'],
  ['u', '#7', '#0'],
  ['=', '#g', '#v'],
];

const base64 = (s) => Buffer.from(s).toString('base64');
const invertir = (s) => [...s].reverse().join('');
const cifrar = (s, paso) => CIFRADO.reduce((acc, fila) => acc.replaceAll(fila[0], fila[paso]), s);

export function credencial(aaaammdd) {
  const username = base64(`${aaaammdd}sofse`);
  const mitad = invertir(cifrar(base64(username), 1));
  const password = encodeURIComponent(invertir(cifrar(base64(mitad), 2)));
  return { username, password };
}

// No está claro si la API usa la fecha argentina o la UTC. Entre las 21 y las
// 24 son distintas: ahí devuelve las dos, primero la argentina.
export function credencialesPosibles(ahora) {
  const dia = (ms) => new Date(ms).toISOString().slice(0, 10).replaceAll('-', '');
  const utc = ahora.getTime();
  const argentina = utc - 3 * 60 * 60 * 1000;
  return [...new Set([dia(argentina), dia(utc)])].map(credencial);
}