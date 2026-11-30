/// @file test_bateria.cpp
/// @brief Testes da leitura da bateria (`Bateria.h`): divisor, carga em % e o monitor de bateria fraca.
/// Roda no computador: `pio test -e native -f test_bateria`.

#include <unity.h>

#include "Bateria.h"

using namespace micromouse;

void setUp() {}
void tearDown() {}

void test_divisor_devolve_a_tensao_da_bateria() {
  // 8,4 V na bateria: 8400 x 33 / 133 = 2084 mV no pino (a conta do divisor 100 k / 33 k).
  TEST_ASSERT_UINT32_WITHIN(10, 8400, bateriaMvDoPino(2084));
  TEST_ASSERT_UINT32_WITHIN(10, 6600, bateriaMvDoPino(1639));
  TEST_ASSERT_EQUAL_UINT32(0, bateriaMvDoPino(0));
}

void test_percentual_entre_o_corte_e_a_carga_plena() {
  TEST_ASSERT_EQUAL_UINT8(0, bateriaPercentual(6000));
  TEST_ASSERT_EQUAL_UINT8(0, bateriaPercentual(BATERIA_CORTE_MV));
  TEST_ASSERT_EQUAL_UINT8(50, bateriaPercentual(7500));
  TEST_ASSERT_EQUAL_UINT8(100, bateriaPercentual(BATERIA_PLENA_MV));
  TEST_ASSERT_EQUAL_UINT8(100, bateriaPercentual(8600));
}

void test_monitor_comeca_sem_medida_e_avisa_cada_mudanca() {
  MonitorBateria monitor;
  TEST_ASSERT_EQUAL(SituacaoBateria::SemMedida, monitor.situacao());
  TEST_ASSERT_FALSE(monitor.atualizar(0));  // só USB: continua sem medida, sem aviso
  TEST_ASSERT_TRUE(monitor.atualizar(7800));
  TEST_ASSERT_EQUAL(SituacaoBateria::Ok, monitor.situacao());
  TEST_ASSERT_FALSE(monitor.atualizar(7700));  // mesma situação: sem aviso
  TEST_ASSERT_TRUE(monitor.atualizar(6500));
  TEST_ASSERT_EQUAL(SituacaoBateria::Fraca, monitor.situacao());
  TEST_ASSERT_EQUAL_STRING("fraca", nomeDaSituacaoBateria(monitor.situacao()));
}

void test_histerese_evita_o_aviso_piscar() {
  MonitorBateria monitor;
  monitor.atualizar(7800);
  monitor.atualizar(6500);  // fraca
  // O motor para, a tensão sobe um pouco acima do corte, mas dentro da histerese: continua fraca.
  TEST_ASSERT_FALSE(monitor.atualizar(BATERIA_CORTE_MV + 50));
  TEST_ASSERT_EQUAL(SituacaoBateria::Fraca, monitor.situacao());
  TEST_ASSERT_TRUE(monitor.atualizar(BATERIA_CORTE_MV + BATERIA_HISTERESE_MV));
  TEST_ASSERT_EQUAL(SituacaoBateria::Ok, monitor.situacao());
}

void test_chave_desligada_volta_a_sem_medida() {
  MonitorBateria monitor;
  monitor.atualizar(7800);
  TEST_ASSERT_TRUE(monitor.atualizar(30));
  TEST_ASSERT_EQUAL(SituacaoBateria::SemMedida, monitor.situacao());
}

void test_leitura_acima_de_uma_lipo_2s_e_invalida() {
  // ADC saturado: cerca de 3150 mV no pino dão 12,7 V pela conta do divisor (o valor visto no painel).
  const uint32_t saturado = bateriaMvDoPino(3150);
  TEST_ASSERT_UINT32_WITHIN(50, 12700, saturado);
  TEST_ASSERT_FALSE(bateriaMedidaValida(saturado));
  TEST_ASSERT_TRUE(bateriaMedidaValida(BATERIA_PLENA_MV));
  TEST_ASSERT_TRUE(bateriaMedidaValida(BATERIA_MAXIMA_VALIDA_MV));
  TEST_ASSERT_FALSE(bateriaMedidaValida(BATERIA_MAXIMA_VALIDA_MV + 1));
  TEST_ASSERT_FALSE(bateriaMedidaValida(BATERIA_MINIMA_MEDIDA_MV - 1));
}

void test_telemetria_manda_zero_quando_a_medida_nao_vale() {
  TEST_ASSERT_EQUAL_UINT16(7800, bateriaMvParaTelemetria(7800));
  TEST_ASSERT_EQUAL_UINT16(0, bateriaMvParaTelemetria(12735));  // 12,7 V: não é LiPo 2S
  TEST_ASSERT_EQUAL_UINT16(0, bateriaMvParaTelemetria(30));     // só USB
  TEST_ASSERT_EQUAL_UINT16(6420, bateriaMvParaTelemetria(6420)); // fraca, mas plausível: vai
}

void test_monitor_avisa_leitura_invalida_e_volta_ao_normal() {
  MonitorBateria monitor;
  monitor.atualizar(7800);
  TEST_ASSERT_TRUE(monitor.atualizar(12735));
  TEST_ASSERT_EQUAL(SituacaoBateria::LeituraInvalida, monitor.situacao());
  TEST_ASSERT_EQUAL_STRING("leitura_invalida", nomeDaSituacaoBateria(monitor.situacao()));
  TEST_ASSERT_FALSE(monitor.atualizar(11421));  // continua inválida: sem novo aviso
  TEST_ASSERT_TRUE(monitor.atualizar(7900));
  TEST_ASSERT_EQUAL(SituacaoBateria::Ok, monitor.situacao());
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_divisor_devolve_a_tensao_da_bateria);
  RUN_TEST(test_percentual_entre_o_corte_e_a_carga_plena);
  RUN_TEST(test_monitor_comeca_sem_medida_e_avisa_cada_mudanca);
  RUN_TEST(test_histerese_evita_o_aviso_piscar);
  RUN_TEST(test_chave_desligada_volta_a_sem_medida);
  RUN_TEST(test_leitura_acima_de_uma_lipo_2s_e_invalida);
  RUN_TEST(test_telemetria_manda_zero_quando_a_medida_nao_vale);
  RUN_TEST(test_monitor_avisa_leitura_invalida_e_volta_ao_normal);
  return UNITY_END();
}
