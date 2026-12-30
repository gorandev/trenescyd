import { crearApi } from './api.js';
import { crearServicio } from './servicio.js';

const INTERVALO_MS = 45_000; // igual que la app oficial: no bajarlo

const estacion = Number(process.env.ESTACION || 35); // 35 = Belgrano R
const puerto = Number(process.env.PUERTO || 8035);
if (!Number.isInteger(estacion)) throw new Error('ESTACION tiene que ser un número');

const { actualizar, servidor } = crearServicio({ pedirArribos: crearApi(), estacion });

servidor.listen(puerto, () => console.log(`Estación ${estacion}: http://localhost:${puerto}/trenes`));
actualizar();
setInterval(actualizar, INTERVALO_MS);

for (const senal of ['SIGTERM', 'SIGINT']) process.on(senal, () => process.exit(0));