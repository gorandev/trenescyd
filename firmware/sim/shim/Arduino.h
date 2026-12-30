// Lo poco de Arduino que usa el cartel, para compilarlo en la computadora.
#pragma once
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <string>

using String = std::string;

uint32_t millis();
void delay(uint32_t ms);

struct SerialSim {
  void begin(int) {}
  void println(const char *s) { puts(s); }
  void printf(const char *formato, ...) {
    va_list args;
    va_start(args, formato);
    vprintf(formato, args);
    va_end(args);
  }
};
inline SerialSim Serial;