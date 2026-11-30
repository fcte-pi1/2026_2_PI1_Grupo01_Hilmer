/// @file test_agenda_envio_mapa.cpp
/// @brief Testes de quando o robô manda o mapa ao banco: durante a corrida, a cada período, e uma última
/// vez no fim, com até 3 tentativas. Inclui a serialização do mapa no formato que `registrar_mapa` aceita.
/// Roda no computador: `pio test -e native -f test_agenda_envio_mapa`.

#include <ArduinoJson.h>
#include <unity.h>

#include "AgendaEnvioMapa.h"
#include "Mapa.h"
#include "MapaJson.h"

using namespace micromouse;

void setUp() {}
void tearDown() {}

// ---------------------------------------------------------------- durante a corrida

void test_nada_sai_antes_de_o_banco_saber_o_tamanho_do_labirinto() {
  AgendaEnvioMapa agenda(3000);
  agenda.iniciarCorrida(1000);
  TEST_ASSERT_FALSE(agenda.deveEnviar(1000, false, false));
  TEST_ASSERT_FALSE(agenda.deveEnviar(50000, false, true));  // nem o final
}

void test_primeiro_envio_sai_logo_e_os_seguintes_a_cada_periodo() {
  AgendaEnvioMapa agenda(3000);
  agenda.iniciarCorrida(1000);
  TEST_ASSERT_TRUE(agenda.deveEnviar(1000, true, false));
  agenda.registrarEnvio(1000, true, false);
  TEST_ASSERT_FALSE(agenda.deveEnviar(2000, true, false));
  TEST_ASSERT_FALSE(agenda.deveEnviar(3999, true, false));
  TEST_ASSERT_TRUE(agenda.deveEnviar(4000, true, false));
}

void test_falha_durante_a_corrida_espera_o_periodo_para_tentar_de_novo() {
  AgendaEnvioMapa agenda(3000);
  agenda.iniciarCorrida(0);
  agenda.registrarEnvio(0, false, false);
  TEST_ASSERT_FALSE(agenda.deveEnviar(1000, true, false));
  TEST_ASSERT_TRUE(agenda.deveEnviar(3000, true, false));
  TEST_ASSERT_FALSE(agenda.envioFinalFeito());
}

void test_sobrevive_a_volta_do_millis() {
  AgendaEnvioMapa agenda(3000);
  const uint32_t quaseNoFim = 0xFFFFF000u;
  agenda.iniciarCorrida(quaseNoFim);
  agenda.registrarEnvio(quaseNoFim, true, false);
  TEST_ASSERT_FALSE(agenda.deveEnviar(quaseNoFim + 100, true, false));
  TEST_ASSERT_TRUE(agenda.deveEnviar(quaseNoFim + 3000, true, false));  // já passou de 0xFFFFFFFF
}

// ---------------------------------------------------------------- fim da corrida

void test_no_fim_o_envio_final_sai_na_hora_sem_esperar_o_periodo() {
  AgendaEnvioMapa agenda(3000);
  agenda.iniciarCorrida(0);
  agenda.registrarEnvio(0, true, false);
  TEST_ASSERT_TRUE(agenda.deveEnviar(500, true, true));  // corrida acabou 0,5 s depois do último envio
  agenda.registrarEnvio(500, true, true);
  TEST_ASSERT_TRUE(agenda.envioFinalFeito());
  TEST_ASSERT_FALSE(agenda.deveEnviar(10000, true, true));  // depois do final, nada mais sai
  TEST_ASSERT_FALSE(agenda.deveEnviar(10000, true, false));
}

void test_envio_final_tenta_tres_vezes_e_desiste() {
  AgendaEnvioMapa agenda(3000);
  agenda.iniciarCorrida(0);
  uint32_t t = 100;
  for (uint8_t i = 0; i < TENTATIVAS_ENVIO_FINAL_MAPA; ++i) {
    TEST_ASSERT_TRUE_MESSAGE(agenda.deveEnviar(t, true, true), "deveria tentar o envio final");
    agenda.registrarEnvio(t, false, true);
    t += 3000;
  }
  TEST_ASSERT_TRUE(agenda.desistiuDoFinal());
  TEST_ASSERT_FALSE(agenda.deveEnviar(t + 60000, true, true));
}

void test_envio_final_que_falha_uma_vez_e_depois_chega() {
  AgendaEnvioMapa agenda(3000);
  agenda.iniciarCorrida(0);
  TEST_ASSERT_TRUE(agenda.deveEnviar(10, true, true));
  agenda.registrarEnvio(10, false, true);
  TEST_ASSERT_FALSE(agenda.deveEnviar(1000, true, true));  // a segunda tentativa espera o período
  TEST_ASSERT_TRUE(agenda.deveEnviar(3010, true, true));
  agenda.registrarEnvio(3010, true, true);
  TEST_ASSERT_TRUE(agenda.envioFinalFeito());
  TEST_ASSERT_FALSE(agenda.desistiuDoFinal());
}

void test_corrida_nova_zera_a_agenda() {
  AgendaEnvioMapa agenda(3000);
  agenda.iniciarCorrida(0);
  agenda.registrarEnvio(0, true, true);
  TEST_ASSERT_TRUE(agenda.envioFinalFeito());
  agenda.iniciarCorrida(20000);
  TEST_ASSERT_FALSE(agenda.envioFinalFeito());
  TEST_ASSERT_TRUE(agenda.deveEnviar(20000, true, false));
}

// ---------------------------------------------------------------- o corpo enviado

void test_corpo_do_mapa_tem_a_lista_celulas_que_o_banco_espera() {
  Mapa mapa(DimensaoMapa::Labirinto4x4);
  mapa.registrarParede({0, 0}, Direcao::Oeste, EstadoParede::Parede);
  mapa.registrarParede({0, 0}, Direcao::Norte, EstadoParede::Livre);
  static char saida[TAMANHO_MAX_JSON_MAPA + 1];
  const size_t n = MapaJson::serializar(mapa, saida, sizeof(saida));
  TEST_ASSERT_GREATER_THAN(0, n);

  JsonDocument doc;
  TEST_ASSERT_FALSE(deserializeJson(doc, saida));
  JsonArray celulas = doc["celulas"].as<JsonArray>();
  TEST_ASSERT_EQUAL(16, celulas.size());  // 4×4: nunca mais células que o labirinto (senão o banco recusa)
  JsonObject origem = celulas[0];
  TEST_ASSERT_EQUAL(0, origem["linha"].as<int>());
  TEST_ASSERT_EQUAL(0, origem["coluna"].as<int>());
  TEST_ASSERT_TRUE(origem["parede_oeste"].as<bool>());
  TEST_ASSERT_FALSE(origem["parede_norte"].as<bool>());
  TEST_ASSERT_TRUE(origem["parede_leste"].isNull());  // desconhecida vai como null
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_nada_sai_antes_de_o_banco_saber_o_tamanho_do_labirinto);
  RUN_TEST(test_primeiro_envio_sai_logo_e_os_seguintes_a_cada_periodo);
  RUN_TEST(test_falha_durante_a_corrida_espera_o_periodo_para_tentar_de_novo);
  RUN_TEST(test_sobrevive_a_volta_do_millis);
  RUN_TEST(test_no_fim_o_envio_final_sai_na_hora_sem_esperar_o_periodo);
  RUN_TEST(test_envio_final_tenta_tres_vezes_e_desiste);
  RUN_TEST(test_envio_final_que_falha_uma_vez_e_depois_chega);
  RUN_TEST(test_corrida_nova_zera_a_agenda);
  RUN_TEST(test_corpo_do_mapa_tem_a_lista_celulas_que_o_banco_espera);
  return UNITY_END();
}
