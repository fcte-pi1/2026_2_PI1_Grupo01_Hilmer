# Matriz de riscos: Software

**Gerente:** Cláudio Henrique. **Horizonte:** apresentação final (APT, 02/12/2026). **Avaliação:** 04/11/2026, revista no fechamento da ED2 (23/11) e para a APT (30/11), com os testes no robô real.

Como ler o impacto e a probabilidade: veja [Matriz de riscos](README.md#como-ler).

## Matriz

<!-- mapa:inicio -->
<div class="mapa-calor" markdown="0">
<table>
<tr><th class="canto" rowspan="2">Probabilidade ↓</th><th colspan="5">Impacto →</th></tr>
<tr><th>Muito baixo<br><small>1</small></th><th>Baixo<br><small>2</small></th><th>Médio<br><small>3</small></th><th>Alto<br><small>4</small></th><th>Muito alto<br><small>5</small></th></tr>
<tr><th>Muito provável<br><small>5</small></th><td class="nota-moderada" title="Nota 5 (Moderada)"><span class="ponto">5</span></td><td class="nota-alta" title="Nota 10 (Alta)"><span class="ponto">10</span></td><td class="nota-critica" title="Nota 15 (Crítica)"><span class="ponto">15</span></td><td class="nota-critica" title="Nota 20 (Crítica)"><span class="ponto">20</span></td><td class="nota-critica" title="Nota 25 (Crítica)"><span class="ponto">25</span></td></tr>
<tr><th>Provável<br><small>4</small></th><td class="nota-baixa" title="Nota 4 (Baixa)"><span class="ponto">4</span></td><td class="nota-moderada" title="Nota 8 (Moderada)"><span class="ponto">8</span></td><td class="nota-alta" title="Nota 12 (Alta)"><span class="ponto">12</span><span class="risco">6</span></td><td class="nota-critica" title="Nota 16 (Crítica)"><span class="ponto">16</span></td><td class="nota-critica" title="Nota 20 (Crítica)"><span class="ponto">20</span></td></tr>
<tr><th>Possível<br><small>3</small></th><td class="nota-baixa" title="Nota 3 (Baixa)"><span class="ponto">3</span></td><td class="nota-moderada" title="Nota 6 (Moderada)"><span class="ponto">6</span></td><td class="nota-moderada" title="Nota 9 (Moderada)"><span class="ponto">9</span></td><td class="nota-alta" title="Nota 12 (Alta)"><span class="ponto">12</span><span class="risco">12</span></td><td class="nota-critica" title="Nota 15 (Crítica)"><span class="ponto">15</span><span class="risco">10</span></td></tr>
<tr><th>Improvável<br><small>2</small></th><td class="nota-baixa" title="Nota 2 (Baixa)"><span class="ponto">2</span></td><td class="nota-baixa" title="Nota 4 (Baixa)"><span class="ponto">4</span></td><td class="nota-moderada" title="Nota 6 (Moderada)"><span class="ponto">6</span><span class="risco">7</span><span class="risco">8</span><span class="risco">9</span></td><td class="nota-moderada" title="Nota 8 (Moderada)"><span class="ponto">8</span><span class="risco">3</span><span class="risco">5</span><span class="risco">13</span></td><td class="nota-alta" title="Nota 10 (Alta)"><span class="ponto">10</span><span class="risco">4</span></td></tr>
<tr><th>Rara<br><small>1</small></th><td class="nota-baixa" title="Nota 1 (Baixa)"><span class="ponto">1</span></td><td class="nota-baixa" title="Nota 2 (Baixa)"><span class="ponto">2</span><span class="risco">11</span></td><td class="nota-baixa" title="Nota 3 (Baixa)"><span class="ponto">3</span></td><td class="nota-baixa" title="Nota 4 (Baixa)"><span class="ponto">4</span></td><td class="nota-moderada" title="Nota 5 (Moderada)"><span class="ponto">5</span></td></tr>
</table>
</div>

**Prioridade (maior nota primeiro):** <span class="nota nota-critica">Crítica</span> 10 (15) · <span class="nota nota-alta">Alta</span> 6 (12), 12 (12), 4 (10) · <span class="nota nota-moderada">Moderada</span> 3 (8), 5 (8), 13 (8), 7 (6), 8 (6), 9 (6) · <span class="nota nota-baixa">Baixa</span> 11 (2)
<!-- mapa:fim -->

## Riscos

| **Nº** | **Risco** | **O que acontece se ocorrer** | **Por que essa nota** | **Probabilidade** | **Impacto** | **Nota** |
|:---:|---|---|---|:---:|:---:|:---:|
| 3 | Os parâmetros provisórios (limiares, viés, pulsos por volta) não funcionam no robô real | O robô lê paredes errado, anda distâncias erradas e gira errado | Os parâmetros foram medidos no robô real (PR #556: 73 µm por pulso, 1803 pulsos por 90°, zona morta de 60%, impacto de 2200 mg, parada a 105 mm, limiar lateral de 190 mm) e o robô completou o 4×4 (teste 5.4). O piso e as paredes do labirinto da APT podem pedir ajuste | Improvável (2) | Alto (4) | <span class="nota nota-moderada">8</span> |
| 4 | Um teste ou falha de hardware danifica a placa | Motor, driver, sensor ou ESP32 queimado, sem tempo para repor | Um pino da ESP32 queimou e a placa foi trocada; a causa é hipótese (suspeita do INA226, que ficou fora da montagem). O firmware trava os motores na gravação por OTA, e o README avisa para nunca ligar o USB com a bateria (PR #580) | Improvável (2) | Muito alto (5) | <span class="nota nota-alta">10</span> |
| 5 | O ESP32 reinicia por queda de tensão | A corrida para no meio e o robô perde o mapa | Corridas concluídas no 4×4 e ensaios na PCB sem reinício nem *brownout* (testes 5.3 e 5.7) | Improvável (2) | Alto (4) | <span class="nota nota-moderada">8</span> |
| 6 | Conhecimento concentrado em poucas pessoas e baixa disponibilidade da equipe | Tarefas param quando alguém falta, e ninguém consegue continuar | A maior parte dos PRs de firmware continua com uma pessoa, e parte da equipe ficou ausente na reta final | Provável (4) | Médio (3) | <span class="nota nota-alta">12</span> |
| 7 | Dependência de outras equipes (placa montada, labirinto, bateria) | O software fica esperando para testar | Placa, labirinto 4×4 e bateria foram entregues. Faltam o conserto do divisor da bateria na PCB (o painel mostra "—" desde o PR #575) e a decisão sobre o INA226 | Improvável (2) | Médio (3) | <span class="nota nota-moderada">6</span> |
| 8 | Falhas de integração aparecem tarde | Problemas descobertos perto da apresentação, sem tempo para corrigir | Os defeitos achados em 22/11 (mapa não gravado e bateria em 12,7 V, teste 5.9) foram corrigidos nos PRs #574 e #575, e a regressão da versão `apt-v1` passou inteira (teste 5.10) | Improvável (2) | Médio (3) | <span class="nota nota-moderada">6</span> |
| 9 | Falta memória ou processamento no ESP32 | O firmware não cabe ou fica lento | O firmware do robô usa 81,7% da Flash e 36,1% da RAM (teste 5.10), perto do sinal de alerta de 85% da Flash | Improvável (2) | Médio (3) | <span class="nota nota-moderada">6</span> |
| 10 | O firmware não funciona no teste completo | O robô não completa a corrida na apresentação | O robô completou o 4×4, e a versão `apt-v1` foi marcada depois da regressão. Mas os labirintos 8×4 e 12×4 nunca foram construídos: o robô só os percorreu no simulador, e a APT usa os três | Possível (3) | Muito alto (5) | <span class="nota nota-critica">15</span> |
| 11 | Limites do plano gratuito do Supabase | O banco recusa dados ou o projeto fica pausado, e o dashboard fica sem telemetria | Em 30/11 o banco tinha 90 corridas e 8.711 amostras de telemetria, longe dos limites do plano gratuito | Rara (1) | Baixo (2) | <span class="nota nota-baixa">2</span> |
| 12 | O robô perde a posição por erro acumulado | O mapa fica errado e o robô se perde no labirinto | A correção pela posição das paredes ficou desligada no robô real (PR #558), e o 8×4 e o 12×4, com caminhos mais longos, acumulam mais erro que o 4×4 | Possível (3) | Alto (4) | <span class="nota nota-alta">12</span> |
| 13 | Dado do tema ausente ou errado no dashboard | A nota de cada labirinto é multiplicada por 0,75 se os dados não forem mostrados no software | O mapa passou a ser gravado (PR #574) e a bateria mostra "—" em vez de 12,7 V (PR #575). A tensão real da bateria só aparece depois do conserto do divisor na PCB | Improvável (2) | Alto (4) | <span class="nota nota-moderada">8</span> |

## Possíveis soluções

| **Nº** | **Risco** | **Como evitar** | **Se acontecer** |
|:---:|---|---|---|
| 3 | Os parâmetros provisórios (limiares, viés, pulsos por volta) não funcionam no robô real | Manter os parâmetros num só lugar (`main.cpp` e `Configuracao*.h`) e repetir a calibração do boot em cada labirinto | Ajustar o parâmetro com o robô no labirinto da APT, registrar o valor novo e rodar os testes nativos de novo. Se faltar tempo, usar velocidade e ganhos mais baixos: uma volta lenta ainda cumpre o objetivo em 10 minutos |
| 4 | Um teste ou falha de hardware danifica a placa | Gravar só pelo Wi-Fi com a bateria ligada; nunca ligar o USB com a bateria; manter o INA226 desconectado e conferir as tensões no soquete antes de encaixar a ESP32 | Trocar pela ESP32 reserva, gravar a `apt-v1` e registrar o que causou o dano |
| 5 | O ESP32 reinicia por queda de tensão | Manter as saídas dos reguladores conferidas antes de cada sessão e a aceleração gradual dos motores | Reiniciar a corrida e levar a medição de tensão para a energia investigar a causa |
| 6 | Conhecimento concentrado em poucas pessoas e baixa disponibilidade da equipe | Documentar como gravar e operar o robô (README da `apt-v1`) e levar duas pessoas que saibam operar o painel e o telnet na APT | Quem estiver presente segue o roteiro do README e o checklist pré-corrida |
| 7 | Dependência de outras equipes (placa montada, labirinto, bateria) | Conserto do divisor da bateria com a eletrônica e a energia, com prazo antes da APT | Operar com a tensão medida no multímetro antes de cada corrida, como na energia |
| 8 | Falhas de integração aparecem tarde | Não mudar o firmware na véspera da APT sem repetir a regressão (teste 5.10) | Voltar para a `apt-v1` e registrar a falha como issue |
| 9 | Falta memória ou processamento no ESP32 | Acompanhar a Flash a cada build e não acrescentar funções ao robô antes da APT | Remover código de bancada do ambiente do robô e reduzir os *buffers* |
| 10 | O firmware não funciona no teste completo | Ensaio geral com a `apt-v1` no 4×4 e testes do robô simulado nos três tamanhos (módulos M1 e M4); conferir com o professor como serão os labirintos da APT ([#528](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/528)) | Gravar a `apt-v1`, diagnosticar pelo telnet e, se o robô não correr, mostrar o dashboard com as corridas gravadas e os vídeos dos ensaios |
| 11 | Limites do plano gratuito do Supabase | Usar o projeto toda semana e apagar as corridas de teste antes da APT | Exportar os dados, limpar as tabelas de teste e reativar o projeto pelo painel |
| 12 | O robô perde a posição por erro acumulado | Usar os encoders e o giroscópio, recolocar o robô na célula de partida se ele se perder, e testar trechos longos de corredor no 4×4 | Realinhar o robô numa parede conhecida e seguir com o mapa já explorado |
| 13 | Dado do tema ausente ou errado no dashboard | Uma corrida de conferência com a `apt-v1` antes da APT, olhando os seis dados no painel e no histórico | Mostrar o dado faltante pelo telnet e registrar a falha; a bateria pode ser mostrada pelo multímetro |

## Responsável e sinal de alerta

| **Nº** | **Risco** | **Responsável** | **Sinal de alerta** |
|:---:|---|---|---|
| 3 | Os parâmetros provisórios (limiares, viés, pulsos por volta) não funcionam no robô real | Rafael e Ana Carolina | Robô encostando nas paredes ou parando fora do centro da célula no labirinto da APT |
| 4 | Um teste ou falha de hardware danifica a placa | Cláudio e Elias | Peça aquecendo, cheiro de queimado, sensor que deixa de responder ou USB ligado com a bateria |
| 5 | O ESP32 reinicia por queda de tensão | Elias e Paulo Henrique | Reinício inesperado durante a corrida |
| 6 | Conhecimento concentrado em poucas pessoas e baixa disponibilidade da equipe | Cláudio | Só uma pessoa sabendo gravar ou operar o robô na véspera da APT |
| 7 | Dependência de outras equipes (placa montada, labirinto, bateria) | Ana Carolina Fialho e Cláudio | Divisor da bateria sem conserto até 01/12 |
| 8 | Falhas de integração aparecem tarde | Cláudio | Defeito novo em corrida com a `apt-v1` |
| 9 | Falta memória ou processamento no ESP32 | Ana Carolina | Flash acima de 85% em algum build |
| 10 | O firmware não funciona no teste completo | Cláudio e Ana Carolina | Falha no ensaio geral com a `apt-v1` sem correção no mesmo dia, ou labirinto maior que 4×4 na APT sem teste físico |
| 11 | Limites do plano gratuito do Supabase | Marllon | Painel acima de 70% de qualquer limite, ou projeto pausado |
| 12 | O robô perde a posição por erro acumulado | Cláudio e Ana Carolina | Robô se perdendo em corredores longos ou pose inválida no log |
| 13 | Dado do tema ausente ou errado no dashboard | Marllon e Eduardo | Um dos seis dados do tema sem valor ou com valor impossível no painel |

## Evolução por sprint

Nota de cada risco (probabilidade × impacto) ao fim de cada sprint, com uma frase sobre o que mudou. As Sprints 7 e 8 não tiveram registro separado; os resultados dos testes no robô real entram em **Fechamento (até 23/11)** ([#527](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/527)) e a revisão para a apresentação em **APT (até 01/12)** ([#530](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/530)). Risco resolvido sai da tabela de riscos e continua aqui, com o desfecho.

| **Nº** | **Risco** | **Sprint 6 (até 04/11)** | **Sprint 7 (até 11/11)** | **Sprint 8 (até 18/11)** | **Fechamento (até 23/11)** | **APT (até 01/12)** |
|:---:|---|:---:|:---:|:---:|---|---|
| 1 | Retrabalho no firmware (troca para a ESP32 DevKit e remoção do código do LiDAR) | 9 | — | — | **Resolvido (0).** Firmware do robô migrado para a DevKit ([#489](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/489), 13/11) e código do LiDAR removido (#504). | **Resolvido.** |
| 2 | Atraso na integração com o hardware definitivo (ESP32 DevKit) | 9 | — | — | **Resolvido (0).** Robô montado e testado na PCB definitiva entre 17 e 23/11 (testes 5.3, 5.4 e 5.7). | **Resolvido.** |
| 3 | Os parâmetros provisórios (limiares, viés, pulsos por volta) não funcionam no robô real | 16 | — | — | **8.** Parâmetros medidos no robô real (PR #556) e corridas concluídas no 4×4 (teste 5.4). | **8.** Mantido: recalibrar no labirinto da APT se o piso for diferente. |
| 4 | Um teste ou falha de hardware danifica a placa | 10 | — | — | **10.** Um pino da ESP32 queimou e a placa foi trocada; causa como hipótese (relato da troca e risco 12 da eletrônica). | **10.** Mantido: aviso de nunca ligar USB com bateria (PR #580) e INA226 fora da montagem. |
| 5 | O ESP32 reinicia por queda de tensão | 12 | — | — | **8.** Corridas e ensaios na PCB sem reinício (testes 5.3 e 5.7). | **8.** Mantido. |
| 6 | Conhecimento concentrado em poucas pessoas e baixa disponibilidade da equipe | 12 | — | — | **12.** A maior parte do firmware ficou com uma pessoa, e parte da equipe esteve ausente na reta final. | **12.** Mantido: README da `apt-v1` como roteiro para quem operar o robô. |
| 7 | Dependência de outras equipes (placa montada, labirinto, bateria) | 12 | — | — | **9.** Placa, labirinto e bateria entregues; divisor da bateria e INA226 pendentes. | **6.** Só o divisor da bateria depende de outra equipe. |
| 8 | Falhas de integração aparecem tarde | 12 | — | — | **12.** Sinal de alerta disparou: mapa não gravado e bateria em 12,7 V achados em 22/11 (teste 5.9). | **6.** Corrigidos nos PRs #574 e #575; regressão da `apt-v1` aprovada (teste 5.10). |
| 9 | Falta memória ou processamento no ESP32 | 3 | — | — | **3.** 76% da Flash. | **6.** 81,7% da Flash com o envio do mapa, perto do alerta de 85% (teste 5.10). |
| 10 | O firmware não funciona no teste completo | 15 | — | — | **10.** Corridas concluídas no 4×4 (teste 5.4). | **15.** Versão `apt-v1` marcada, mas o 8×4 e o 12×4 nunca foram testados no robô ([#528](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/528)). |
| 11 | Limites do plano gratuito do Supabase | 2 | — | — | **2.** Volume pequeno. | **2.** 90 corridas e 8.711 amostras em 30/11. |
| 12 | O robô perde a posição por erro acumulado | 16 | — | — | **12.** Correção pelas paredes desligada no robô real (PR #558); 4×4 concluído. | **12.** Labirintos maiores acumulam mais erro. |
| 13 | Dado do tema ausente ou errado no dashboard | — | — | — | **16.** Novo risco: mapa e bateria errados no dashboard (teste 5.9). | **8.** Mapa gravado (PR #574) e bateria "—" (PR #575); falta a tensão real. |

## Histórico de versões

| **Versão** | **Data** | **Descrição** | **Autor(es)** | **Revisor(es)** |
|:----------:|:--------:|---------------|---------------|-----------------|
| 1.0 | 04/11/2026 | Matriz de riscos do software para a ED2: notas, mapa de calor, motivo de cada nota e possíveis soluções | Equipe de Software (riscos); Ana Carolina Fialho (página, notas e soluções) | Cláudio Henrique |
| 1.1 | 04/11/2026 | Revisão do PR #500: notas e textos dos riscos 1, 4 e 9, novas soluções, responsável e sinal de alerta por risco, e evolução por sprint | Cláudio Henrique | — |
| 1.2 | 30/11/2026 | Revisão para o fechamento da ED2 e para a APT ([#527](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/527), [#530](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/530)): riscos 1 e 2 resolvidos, risco 13 novo, notas e motivos revistos com os testes no robô real, colunas Fechamento e APT na evolução | Ana Carolina Fialho | Cláudio Henrique |
