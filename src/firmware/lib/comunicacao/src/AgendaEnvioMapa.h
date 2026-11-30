#pragma once

/// @file AgendaEnvioMapa.h
/// @brief Quando o robô manda o mapa ao banco (`POST /corridas/{id}/mapa`, tabela `mapa_celulas`).
///
/// O mapa vai durante a corrida, de tempos em tempos, para o painel desenhar as paredes ao vivo, e uma
/// última vez quando a corrida termina, para o histórico guardar o mapa final. O banco substitui as
/// células já gravadas (`registrar_mapa` faz *upsert*), então mandar de novo é inofensivo.
///
/// Sem Arduino: a regra é testada no computador (`test_agenda_envio_mapa`); o `main.cpp` só a consulta.

#include <stdint.h>

namespace micromouse {

/// Intervalo entre dois envios do mapa durante a corrida, em ms. Cada envio é uma chamada HTTPS de até
/// `TAMANHO_MAX_JSON_MAPA` bytes, na mesma tarefa da telemetria.
constexpr uint32_t PERIODO_ENVIO_MAPA_MS = 3000;

/// Quantas vezes o envio final é tentado antes de desistir (o banco pode estar fora do ar).
constexpr uint8_t TENTATIVAS_ENVIO_FINAL_MAPA = 3;

class AgendaEnvioMapa {
 public:
  explicit AgendaEnvioMapa(uint32_t periodoMs = PERIODO_ENVIO_MAPA_MS) : periodoMs_(periodoMs) {}

  /// Zera a agenda para uma corrida nova. O primeiro envio pode sair já no próximo ciclo.
  void iniciarCorrida(uint32_t agoraMs) {
    proximoMs_ = agoraMs;
    finalFeito_ = false;
    tentativasFinais_ = 0;
  }

  /// `true` se o ciclo da rede deve mandar o mapa agora.
  /// @param labirintoInformado O banco já sabe o tamanho do labirinto: antes disso, as células podem
  ///        cair fora da malha da corrida e o banco recusaria o mapa inteiro.
  /// @param encerramentoPedido A corrida terminou (objetivo, tempo esgotado ou parada): falta o envio final.
  bool deveEnviar(uint32_t agoraMs, bool labirintoInformado, bool encerramentoPedido) const {
    if (!labirintoInformado || finalFeito_) return false;
    if (encerramentoPedido && tentativasFinais_ == 0) return true;  // o final não espera o período
    if (encerramentoPedido && tentativasFinais_ >= TENTATIVAS_ENVIO_FINAL_MAPA) return false;
    return chegou(agoraMs);
  }

  /// Registra o resultado de um envio feito porque `deveEnviar()` devolveu `true`.
  void registrarEnvio(uint32_t agoraMs, bool sucesso, bool encerramentoPedido) {
    proximoMs_ = agoraMs + periodoMs_;
    if (!encerramentoPedido) return;
    ++tentativasFinais_;
    if (sucesso) finalFeito_ = true;
  }

  /// O mapa final chegou ao banco.
  bool envioFinalFeito() const { return finalFeito_; }

  /// Desistiu do envio final depois de `TENTATIVAS_ENVIO_FINAL_MAPA` falhas.
  bool desistiuDoFinal() const { return !finalFeito_ && tentativasFinais_ >= TENTATIVAS_ENVIO_FINAL_MAPA; }

 private:
  /// Comparação que sobrevive à volta do `millis()` (49 dias).
  bool chegou(uint32_t agoraMs) const { return static_cast<int32_t>(agoraMs - proximoMs_) >= 0; }

  uint32_t periodoMs_;
  uint32_t proximoMs_ = 0;
  bool finalFeito_ = false;
  uint8_t tentativasFinais_ = 0;
};

}  // namespace micromouse
