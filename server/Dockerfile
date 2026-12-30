# Node 22: la imagen oficial de Node 24 no existe para ARM de 32 bits (arm/v7).
FROM node:22-bookworm-slim
WORKDIR /app
COPY . .
# Si un test falla, la imagen no se construye.
RUN npm test
USER node
CMD ["node", "src/index.js"]