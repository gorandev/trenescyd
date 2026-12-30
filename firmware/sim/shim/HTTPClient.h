// HTTPClient con la misma interfaz, hecho con libcurl.
#pragma once
#include <curl/curl.h>
#include "Arduino.h"

namespace sim { extern const char *ejemplo; } // respuesta fija, o nullptr para usar el servidor

constexpr int HTTP_CODE_OK = 200;

class HTTPClient {
public:
  void setConnectTimeout(long ms) { conexionMs = ms; }
  void setTimeout(long ms) { respuestaMs = ms; }
  bool begin(const String &direccion) { url = direccion; return true; }
  int GET() {
    if (sim::ejemplo) { cuerpo = sim::ejemplo; return HTTP_CODE_OK; }
    CURL *curl = curl_easy_init();
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, conexionMs);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, conexionMs + respuestaMs);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &cuerpo);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION,
                     +[](char *datos, size_t, size_t n, void *destino) {
                       static_cast<String *>(destino)->append(datos, n);
                       return n;
                     });
    const CURLcode error = curl_easy_perform(curl);
    long codigo = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &codigo);
    curl_easy_cleanup(curl);
    if (error) printf("(sim) %s\n", curl_easy_strerror(error));
    return error ? -1 : int(codigo);
  }
  String getString() { return cuerpo; }
  void end() {}

private:
  String url, cuerpo;
  long conexionMs = 5000, respuestaMs = 5000;
};