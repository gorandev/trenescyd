#include <initializer_list>
#include <unity.h>
#include "../../src/cartel.h"

static const char *NORMAL =
    R"({"edad":12,"retiro":{"destino":"Retiro","minutos":5},"provincia":{"destino":"J. L. Suarez","minutos":12}})";

void setUp() {}
void tearDown() {}

static Cartel leer(const char *json) {
  Cartel cartel;
  TEST_ASSERT_TRUE(leerCartel(json, cartel));
  return cartel;
}

void lee_los_dos_trenes() {
  const Cartel c = leer(NORMAL);
  TEST_ASSERT_EQUAL(12, c.edadS);
  TEST_ASSERT_TRUE(c.retiro.hay);
  TEST_ASSERT_EQUAL_STRING("Retiro", c.retiro.destino);
  TEST_ASSERT_EQUAL(5, c.retiro.minutos);
  TEST_ASSERT_EQUAL_STRING("J. L. Suarez", c.provincia.destino);
  TEST_ASSERT_EQUAL(12, c.provincia.minutos);
}

void si_falta_un_sentido_el_otro_sigue() {
  const Cartel c = leer(R"({"edad":3,"retiro":null,"provincia":{"destino":"Mitre","minutos":0}})");
  TEST_ASSERT_FALSE(c.retiro.hay);
  TEST_ASSERT_TRUE(c.provincia.hay);
  TEST_ASSERT_EQUAL(0, c.provincia.minutos);
}

void sin_datos_en_el_servidor_borra_los_dos() {
  Cartel c = leer(NORMAL);
  TEST_ASSERT_TRUE(leerCartel(R"({"edad":null,"retiro":null,"provincia":null})", c));
  TEST_ASSERT_FALSE(c.retiro.hay);
  TEST_ASSERT_FALSE(c.provincia.hay);
}

void una_respuesta_invalida_no_toca_lo_anterior() {
  Cartel c = leer(NORMAL);
  for (const char *malo : {"", "<html>", "{}", "[]", R"({"edad":1,"retiro":{"des)"}) {
    TEST_ASSERT_FALSE(leerCartel(malo, c));
    TEST_ASSERT_EQUAL(5, c.retiro.minutos);
  }
}

void minutos_raros_son_no_hay_datos() {
  TEST_ASSERT_FALSE(leer(R"({"edad":1,"retiro":{"destino":"Retiro","minutos":-1}})").retiro.hay);
  TEST_ASSERT_FALSE(leer(R"({"edad":1,"retiro":{"destino":"Retiro","minutos":"5"}})").retiro.hay);
  TEST_ASSERT_FALSE(leer(R"({"edad":1,"retiro":{"minutos":5}})").retiro.hay);
}

void un_destino_larguisimo_se_corta() {
  const Cartel c = leer(R"({"edad":1,"retiro":{"destino":"Springfield, Shelbyville y Ogdenville","minutos":5}})");
  TEST_ASSERT_EQUAL_STRING("Springfield, Shelbyvill", c.retiro.destino);
}

void vence_sumando_la_edad_del_servidor() {
  const Linea linea = leer(R"({"edad":0,"retiro":{"destino":"Retiro","minutos":20}})").retiro;
  TEST_ASSERT_TRUE(lineaVigente(linea, 0, VENCE_S - 1).hay);
  TEST_ASSERT_FALSE(lineaVigente(linea, 0, VENCE_S).hay);
  TEST_ASSERT_TRUE(lineaVigente(linea, 100, VENCE_S - 101).hay);
  TEST_ASSERT_FALSE(lineaVigente(linea, 100, VENCE_S - 100).hay);
  TEST_ASSERT_FALSE(lineaVigente(linea, VENCE_S + 1, 0).hay);
}

void si_el_servidor_calla_descuenta_minutos() {
  const Linea linea = leer(R"({"edad":0,"retiro":{"destino":"Retiro","minutos":1}})").retiro;
  TEST_ASSERT_EQUAL(1, lineaVigente(linea, 0, 59).minutos);
  TEST_ASSERT_EQUAL(0, lineaVigente(linea, 0, 60).minutos);
  TEST_ASSERT_FALSE(lineaVigente(linea, 0, 120).hay); // ya pasó
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(lee_los_dos_trenes);
  RUN_TEST(si_falta_un_sentido_el_otro_sigue);
  RUN_TEST(sin_datos_en_el_servidor_borra_los_dos);
  RUN_TEST(una_respuesta_invalida_no_toca_lo_anterior);
  RUN_TEST(minutos_raros_son_no_hay_datos);
  RUN_TEST(un_destino_larguisimo_se_corta);
  RUN_TEST(vence_sumando_la_edad_del_servidor);
  RUN_TEST(si_el_servidor_calla_descuenta_minutos);
  return UNITY_END();
}