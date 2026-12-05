# Testes de Integração

**Projeto Integrador de Engenharia 1 · 2026/2 · Turma 05 · Grupo 01 (Micromouse)**

**Orientador:** Prof. Dr. Hilmer Rodrigues Neri

## Tabela de testes

| **ID** | **Descrição** | **Data de Início** | **Data de Conclusão** | **Sub-equipes** | **Responsável** | **Resultados Esperados** | **Resultados Obtidos** | **Aprovação Interna (S/N)** | **Aprovação do Orientador (S/N)** | **Observações** |
|:------:|---------------|--------------------|-----------------------|----------------|-----------------|--------------------------|------------------------|:---------------------------:|:--------------------------------:|-----------------|
| 5.1 | [Ensaio Integrado em Protoboard (Energia, Hardware, Firmware e Telemetria Supabase)](integracao/ensaio-integrado-protoboard.md) | 29/10/2026 | 29/10/2026 | Energia, Eletrônica e Software | Elias Oliveira e Cláudio Henrique | Circuito completo energizado em protoboard (sem resistores/capacitores discretos externos), saídas dos 3 reguladores Buck estáveis ($3{,}3\text{ V}$, $5{,}0\text{ V}$ e $6{,}0\text{ V}$), operação da ESP32 DevKit V1, driver DRV8833, motores N20, sensores VL53L0X/MPU6050 e envio de telemetria via Wi-Fi para as Edge Functions do Supabase | Circuito 100% energizado e aferido com multímetro; leitura em tempo real dos sensores ToF no firmware; driver acionando o motor esquerdo (motor direito e os dois motores juntos pendentes na #483); conexão Wi-Fi e chamadas HTTPS (`POST /corridas` $\rightarrow$ `201` e `POST /telemetria` $\rightarrow$ `200`) gravando lotes diretamente na tabela `public.telemetria` do Supabase | S | — | Detalhamento completo, plano de ligação, aferição com multímetro, foto e vídeos em [7.5.1 Ensaio Integrado em Protoboard](integracao/ensaio-integrado-protoboard.md) |
| 5.2 | [Telemetria por Wi-Fi: rede da demonstração, rede reserva e reenvio](integracao/telemetria-wifi-rede-reserva.md) | 10/11/2026 | 10/11/2026 | Software | Cláudio Henrique | Rede principal e reserva em 2,4 GHz definidas e testadas; troca automática entre elas; com o Wi-Fi caindo ou sem rede, a telemetria fica no buffer (600 amostras) e chega toda ao banco ao reconectar, sem perda e sem duplicata; com o buffer cheio, as amostras mais antigas são descartadas | Principal: hotspot Android; reserva: iPhone. Troca para a reserva em 11 s e de volta à principal em 12 s; queda real de 39 s com 239 amostras gravadas sem perda e sem duplicata; corrida inteira sem rede (600 amostras) enviada em 6 s; com 650 amostras, as 50 mais antigas descartadas. Contagens conferidas no banco | S | — | Ensaio em bancada numa ESP32-S3 avulsa. Detalhes, varredura das redes do laboratório e conferência no banco em [7.5.2](integracao/telemetria-wifi-rede-reserva.md) |
| 5.3 | [Integração de Energia na PCB Física, Segurança Elétrica e Alimentação do Sistema](energia/integracao-pcb-alimentacao.md) | 17/11/2026 | 19/11/2026 | Energia, Eletrônica e Software | Elias, Cláudio, Bruno, Aline, Ana Carolina e Paulo | PCB física soldada (3× Bucks MP1584EN, MPU6050, DRV8833, soquete removível para ESP32 DevKit V1, chicote XT60 e conectores de 6 pinos) sem curtos entre barramentos; polaridade e chave geral validadas com checklist; LiPo 2S alimentando ESP32 (via `VIN` sem USB), sensores, driver e motores com tensões estáveis | PCB soldada e validada sem curtos entre barramentos; ESP32 DevKit V1 montada em dois barramentos fêmea removíveis; chicote XT60 polarizado e chave geral conferidos com checklist pré-corrida; sistema alimentado pela LiPo 2S sem cabo USB com saídas estáveis em **3,3 V**, **5,1 V** e **6,6 V** (folga positiva para os motores, pequenas variações dentro do esperado). Sem LM2596/BMS/PPTC e INA226 desconectado | S | — | Issues `#212`, `#537` e `#103`. Detalhamento completo, checklist pré-corrida e espaço para evidências em [7.2.2 Integração de Energia na PCB e Sistema](energia/integracao-pcb-alimentacao.md) |
| 5.4 | [Corrida autônoma no labirinto 4×4 com o sistema completo](#54-corrida-autonoma-no-labirinto-44) | 21/11/2026 | 23/11/2026 | Software, Eletrônica, Energia e Estrutura | Cláudio Henrique | Com o robô na célula oficial de largada, sem nenhum toque depois da largada: explorar o labirinto, detectar as paredes, chegar ao canto oposto em até 10 minutos e parar no centro da célula do objetivo. Ao passar de 10 minutos, encerrar a corrida como não concluída | Corridas concluídas nos dois desenhos de labirinto 4×4: tentativas 56, 57, 60, 61 e 64 no primeiro desenho, de 21,8 s a 22,9 s, e tentativa 68 no segundo, com becos e entradas laterais, em 31,2 s. As tentativas 47 (10:00,541) e 66 (10:00,608) passaram do limite e foram encerradas como "Não concluída". Todas aparecem no histórico do dashboard com "Desafio cumprido: SIM" ou "NÃO" | S | — | Issue `#185`. As conclusões vieram depois de ajustes no firmware (detalhes em 5.4 abaixo); ainda não há série de repetições seguidas com o firmware final |
| 5.5 | [Ponta a ponta: robô, Edge Functions, banco e dashboard](#55-ponta-a-ponta-robo-banco-e-dashboard) | 21/11/2026 | 23/11/2026 | Software | Cláudio Henrique | A corrida criada pelo robô aparece no painel ao vivo; telemetria (posição, orientação, velocidade, tensão e tempo), logs e situação chegam em tempo real; ao final, a corrida fica gravada no histórico com tempo final, velocidade média e de pico, bateria e desafio cumprido (S/N); nenhuma amostra perdida ou duplicada | Corridas acompanhadas ao vivo no dashboard e gravadas no histórico com os campos esperados. Exemplo (corrida 70): 22,830 s, velocidade média 0,07 m/s e pico 0,16 m/s, com o trajeto da largada ao objetivo e os logs do robô. Conferência no banco em 30/11/2026: 56 corridas com telemetria, 8.711 amostras, nenhuma duplicada e nenhuma lacuna na numeração | S | — | Issue `#232`. Pendente: conserto do divisor da bateria na PCB; desde o PR #575 o painel mostra "—" em vez da leitura impossível de 12,7 V |
| 5.6 | [Mapeamento de um labirinto com becos e entradas laterais](#56-mapeamento-de-um-labirinto-com-becos-e-entradas-laterais) | 21/11/2026 | 23/11/2026 | Software e Eletrônica | Cláudio Henrique | O robô monta o mapa durante a corrida (paredes e aberturas de cada célula), não marca abertura como parede e chega ao objetivo sem precisar reiniciar o mapa; o mapa e o trajeto aparecem no dashboard | No segundo desenho, depois do ajuste das aberturas laterais, as entradas laterais da 2ª e da 3ª célula do corredor e o beco sem saída foram mapeados e o robô seguiu até o objetivo sem reiniciar o mapa. Nas leituras do labirinto de teste, paredes laterais ficaram entre 105 e 146 mm e aberturas entre 200 e 237 mm | S | — | Exigiu o limiar de abertura lateral de 190 mm em 4 amostras seguidas. No histórico, as corridas consultadas em 22/11 não tinham o mapa gravado (tabela `mapa_celulas` vazia): só o trajeto aparece |
| 5.7 | [Integração dos motores de tração (DRV8833, N20 e operação autônoma)](#57-integracao-dos-motores-de-tracao) | 19/11/2026 | 23/11/2026 | Energia, Eletrônica, Estrutura e Software | Paulo Melo | Acionamento simultâneo dos dois N20 pelo `DRV8833` na `ESP32 DevKit V1` com LiPo 2S ($V_M = 6{,}0\text{ V}$ / $6{,}6\text{ V}$ na PCB), realizando avanço reto, giro no eixo e freio ativo sem *brownout* (`#483`) | Os dois N20 operaram juntos no robô autônomo (sem USB) em avanço reto, giro contínuo no eixo e parada limpa (PWM $20\text{ kHz}$, zona morta $60\%$, limite $80\%$). Na `main`, concluiu corridas 4×4 ($21{,}8\text{ s}$–$31{,}2\text{ s}$) | S | — | Fecha `#483` da `5.1`. Resumo abaixo; detalhes em [7.5.3](integracao/integracao-motores.md) |
| 5.8 | [Largada e parada remotas pelo dashboard](#58-largada-e-parada-remotas-pelo-dashboard) | 17/11/2026 | 23/11/2026 | Software e Eletrônica | Cláudio Henrique | O robô não tem botão de largada: o operador dá a largada pelo botão INICIAR do dashboard. O comando chega ao robô, que confirma nos logs e larga; o botão de parar interrompe a corrida | Nas corridas da 5.4, a largada foi dada pelo INICIAR sem tocar no robô. Os logs da corrida 70 mostram a sequência completa: "Comando do painel recebido (comando=iniciar)", "Largada pedida", "Largada liberada: o robô começou" e o início da navegação, no mesmo segundo | S | — | Parada de emergência também pelo console remoto (telnet, comando `X`) e pela chave geral. O parar do painel pode levar até 1,5 s mais a chamada HTTPS |
| 5.9 | [Consulta das corridas concluídas no dashboard (histórico)](#59-consulta-das-corridas-concluidas-no-dashboard) | 22/11/2026 | 23/11/2026 | Software | Ana Carolina Fialho | Com o robô desligado, escolher um labirinto ou todos e abrir uma corrida concluída: ver mapa, trajeto (com reprodução), gráfico de velocidade × tempo, tempo final, velocidade média e de pico, bateria, desafio cumprido (S/N) e logs do robô daquela corrida | Feito com os dados reais do banco (70 corridas): as corridas 66 (não concluída, 10:00,608) e 70 (concluída, 22,830 s) abriram com trajeto, gráfico, cartões e logs. O teste revelou três falhas: velocidade média mostrada como 0,00 m/s em corrida que andou (corrigida no PR #559), mapa não gravado e bateria com 12,7 V | S | — | Issue `#557`, PR `#559`. 184 testes automatizados do frontend passando, com o Supabase simulado |
| 5.10 | [Regressão da versão da APT (`apt-v1`)](#510-regressao-da-versao-da-apt-apt-v1) | 30/11/2026 | 30/11/2026 | Software | Ana Carolina Fialho | Toda a suíte de testes passando na mesma versão do firmware, com a Flash abaixo de 85%, e essa versão marcada no Git para a APT | Na `main` (commit `38cd9fb`, com o envio do mapa e a bateria sem medida): 847 testes nativos do firmware, 6 ambientes da placa compilando, 73 testes dos scripts de bancada, 145 do backend e 187 do frontend, todos passando. Robô com 36,1% da RAM e 81,7% da Flash. Tag `apt-v1` criada nesse commit | S | — | Issue `#528`. Os labirintos 8×4 e 12×4 não foram construídos (custo e transporte): o ensaio geral da APT é no 4×4 |
| 5.11 | [Colisão e recuperação no labirinto físico](#511-colisao-e-recuperacao-no-labirinto-fisico) | 27/11/2026 | 01/12/2026 | Software | Eduardo Viana | No labirinto 4×4 físico: passar pelos corredores sem encostar nas paredes, mesmo começando fora do centro; parar antes de encostar na parede da frente; depois de uma batida, recuar e retomar a exploração com o mapa igual ao de antes; falhas registradas com o log e a causa provável | Sem sessão de teste provocado: logs de 11 corridas reais com colisão. 36 paradas diante da parede, nenhuma encostando (ToF frontal de 33 a 66 mm). 41 colisões (40 com o robô preso e 1 impacto de 2269 mg): em 35 o robô recuou e voltou a perceber; 5 foram a 5ª colisão seguida, que encerra a corrida em falha. As corridas 88 e 102 chegaram ao objetivo depois de bater. Causa principal: robô preso em quina | Parcial | — | Issue `#525`. Faltam as passagens começando fora do centro e as batidas provocadas com o mapa comparado antes e depois. Nas corridas 82 e 91 o mapa foi reiniciado logo depois de uma colisão |
| 5.12 | [Latência da telemetria (RNF05)](#512-latencia-da-telemetria-rnf05) | 21/11/2026 | 01/12/2026 | Software | Marllon Fausto | Pelo menos 50 amostras, 95% delas exibidas em até 2 s após a leitura (RNF05) | Trecho robô → banco: 2029 amostras em 26 corridas reais, 98,8% abaixo de 2 s (mediana 0,09 s, P95 0,56 s). Trecho banco → tela não medido | S | — | Issue `#237`. Atraso relativo: a parte fixa do envio HTTPS fica de fora (o robô não tem relógio de parede) |
| 5.13 | [Tempo de inicialização e autocalibração (RNF08 e RNF09)](#513-tempo-de-inicializacao-e-autocalibracao-rnf08-e-rnf09) | 27/11/2026 | 01/12/2026 | Software | Rafael Lima e Ana Carolina Fialho | 10 medições do tempo de autocalibração dos sensores até 1 s (RNF08) e 10 medições do tempo de inicialização até o robô ficar pronto para a largada em até 2 s (RNF09), com média, máximo e causas/propostas caso falhe | Autocalibração (17 boots em `logs_robo`): média 198 ms, mediana 141 ms, mín. 10 ms, máx. 716 ms, 17/17 dentro de 1 s (`no_prazo = true`), mas nenhum boot concluiu a calibração dos ToF como calibrada (9 `desvio_fora_da_faixa`, 6 `recusada_por_movimento`, 2 `falha_sensor`); o robô seguiu só com o giroscópio. Boot até o autoteste I²C (`boot_ms`): 5 arquivos gravados de 321 a 328 ms (mediana 322 ms), mais 4 leituras de 329 a 391 ms, todas abaixo de 2 s. Tempo total até `aguardando_largada` não pôde ser medido pelos logs do painel (chegam em lote com o mesmo horário) | Parcial | — | Issue `#526`. Numeração `5.13` reserva `5.12` para o PR `#585`. Em 7 de 24 boots houve `falha_imu` (4 seguidos pela USB em 01/12, voltando após reinício do I²C). Pendente: concluir calibração dos ToF no boot e medir `pronto_ms` até `aguardando_largada` |

## Regras do tema e onde são comprovadas

O tema do projeto define o que o teste de integração deve demonstrar: o sistema completo resolvendo um dos labirintos, com 10 minutos por desafio e os dados exibidos no software. A tabela abaixo liga cada regra ao teste que a comprova.

| Regra do tema | Teste | Resultado |
|---|---|---|
| Resolver o labirinto de forma autônoma, sem intervenção humana | 5.4, 5.8 | Aprovado: largada pelo dashboard e nenhum toque no robô durante a corrida |
| Monitorar a própria localização | 5.4, 5.7 | Aprovado: posição pelos encoders e pela IMU, mostrada ao vivo no dashboard |
| Descobrir as paredes e mapear o labirinto | 5.6 | Aprovado na corrida; o mapa de paredes não fica gravado no histórico (pendente) |
| Detectar quando alcançou o objetivo | 5.4 | Aprovado: o robô para na célula do objetivo e a corrida é registrada com "Desafio cumprido: SIM" |
| Largada num beco sem saída em um canto; objetivo no canto diametralmente oposto | 5.4 | Aprovado: largada na célula oficial do canto e chegada ao canto oposto |
| Até 10 minutos por desafio | 5.4 | Aprovado: corridas concluídas de 21,8 s a 31,2 s; ao passar de 10:00, a corrida é encerrada como não concluída |
| Código e memória sobre o labirinto não podem ser alterados durante a corrida | 5.8 | Atendido: durante a corrida o dashboard só envia largada e parada; a gravação do firmware (cabo ou OTA) é feita com o robô parado, e os motores travam quando ela começa |
| Exibir em tempo real, no sistema web: tipo do labirinto, trajeto, consumo de bateria, velocidade média, tempo de conclusão e desafio cumprido (S/N) | 5.5 | Aprovado para cinco dos seis dados; o consumo de bateria aparece com valor errado (12,7 V numa LiPo 2S) e a correção está pendente |
| Guardar os dados finais em banco de dados e consultar por um labirinto ou por todos | 5.5, 5.9 | Aprovado |
| No máximo 16,5 cm de comprimento ou largura | 7.1 (teste 1.8) | Aprovado: 120 × 108,7 mm, com as rodas |
| Pista 4×4 de testes com condições análogas às da competição | 7.1 (teste 1.22) | Construída: 72 × 72 cm, paredes brancas com topo vermelho e piso preto, em MDF |
| Nota por tentativa (10; 7,5; 5) e fator 0,75 se os dados não forem mostrados no software | 5.4, 5.5 | O dashboard calcula a nota pela tentativa e mostra os dados; nos testes a nota saiu 0 porque as tentativas passaram de 3 |

## Problemas encontrados na integração

| Problema | O que aconteceu | Ação | Situação |
|---|---|---|---|
| **Pino da ESP32 queimado** | Com o robô montado, os sensores deixaram de responder. O robô ainda andava quando controlado remotamente, mas não navegava sozinho: os sensores funcionavam, porém a ESP32 não reconhecia as leituras deles. Cada sensor foi testado separadamente e a falta de resposta persistiu. Foi constatado que um pino da ESP32 queimou | A placa ESP32 DevKit V1 foi substituída por outra. Com a placa nova, os sensores voltaram a ser reconhecidos e o robô voltou a navegar de forma autônoma, até completar as corridas da 5.4 | Resolvido. O que provocou a queima não foi confirmado e permanece como hipótese ([relato da troca](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/blob/documentacao/hw/relatorios/troca-esp32.md); risco 12 da matriz de riscos da eletrônica) |
| **INA226 fora da montagem** | Há suspeita de que o módulo de medição de corrente INA226 tenha contribuído para a queima do pino da ESP32 | O INA226 foi mantido desconectado na placa final | Em aberto: a relação com a falha não foi confirmada, e o robô está sem medição de corrente |
| **Leitura da tensão da bateria** | O dashboard mostra 12,7 V e 100% de bateria, mas a LiPo 2S chega no máximo a 8,4 V | Conferir a conversão do ADC no GPIO34 (divisor de 100 kΩ e 33 kΩ) com um multímetro | Em aberto (ver 5.5) |
| **Mapa de paredes não gravado no histórico** | As corridas consultadas no histórico não têm registros na tabela `mapa_celulas`; o detalhe mostra só o trajeto | Conferir o envio do mapa pelo firmware ao fim da corrida | Em aberto (ver 5.6 e 5.9) |
| **Robô preso em quinas e aberturas lidas como parede** | Os sensores laterais ficam na diagonal e batiam na quina vizinha | Desvio de quina, ré curta antes do giro e perfil das leituras laterais (190 mm em 4 amostras) | Resolvido (ver 5.4 e 5.6) |
| **Robô ainda preso em quinas** | Nas corridas de 27/11 a 01/12, 40 das 41 colisões foram de robô preso (motor com potência e ToF frontal parado), com a frente livre e um lado perto da parede. Em 5 corridas, 5 colisões seguidas encerraram a corrida em falha | Ajustes do giro preso e da patinagem; repetir a 5.11 com a versão corrigida | Em aberto (ver 5.11) |
| **Posição perdida depois de colisões** | Nas corridas 86 e 97, a odometria na falha marcava 435 e 699 mm a leste com o robô na coluna 0. Na 97, isso encerrou a corrida em "célula fora do mapa" 5 s depois da 2ª colisão | Verificar se as rodas girando com o robô preso contam como deslocamento | Em aberto (ver 5.11) |
| **Corrida concluída depois de falhar** | A corrida 86 está no banco como concluída, com 269,6 s, mas o log mostra a navegação parada em falha por colisões seguidas 30 s depois da largada, sem movimento até o encerramento | Conferir como a corrida foi encerrada e se um encerramento manual pode marcá-la como concluída | Em aberto (ver 5.11) |
| **Autocalibração dos ToF não conclui no boot** | Nos 17 boots com registro de calibração de 27/11 a 01/12, nenhum terminou calibrado: 9 deram `desvio_fora_da_faixa`, 6 `recusada_por_movimento` e 2 `falha_sensor`. O robô seguiu só com a calibração do giroscópio | Revisar `REFERENCIAS_TOF_NA_LARGADA` (54 mm a 90°, desvio máximo de 30 mm) para os ToF laterais na diagonal (105–175 mm) e repetir o ensaio com o robô imóvel | Em aberto (ver 5.13) |
| **Falha intermitente do MPU6050 no boot (`falha_imu`)** | O MPU6050 falhou no boot em 7 de 24 boots no período (27/11 a 01/12) e nas 4 vezes seguidas em que a placa foi reiniciada pela USB em 01/12, voltando após reinício do I²C | Investigar mau contato no módulo MPU6050 ou nos fios do barramento I²C (hipótese ainda em investigação, não confirmada) | Em aberto (ver 5.13) |

## Detalhamento dos testes

Cada teste da tabela tem abaixo o procedimento, os resultados e as pendências. Os testes 5.1 a 5.3 estão detalhados nas páginas citadas na própria tabela.

O teste de integração avalia o sistema completo resolvendo o labirinto, com os dados exibidos no software. O caminho dos dados é:

1. O robô (ESP32 DevKit V1) lê os 3 sensores VL53L0X, a IMU e os encoders, decide o movimento e monta o mapa.
2. A telemetria segue por Wi-Fi para as Edge Functions do Supabase, que gravam no banco. Sem rede, as amostras ficam num buffer de 600 posições e são reenviadas ao reconectar (5.2).
3. O dashboard recebe os dados em tempo real, guarda o histórico e envia ao robô os comandos de largada e parada.

### 5.4 Corrida autônoma no labirinto 4×4

**Procedimento.** Robô na célula oficial de largada (canto, com paredes atrás e de lado), virado para a parede da frente e na mesma rede Wi-Fi do computador. Largada pelo botão INICIAR do dashboard, sem tocar no robô durante a corrida. Acompanhamento ao vivo pelo dashboard (trajeto, velocidade e logs) e pelo console remoto (telnet). O objetivo é o canto oposto à largada, como no tema. Foram usados dois desenhos de labirinto 4×4: o primeiro, em que o robô foi calibrado, e um segundo, montado depois, com becos e entradas laterais.

| Critério | Resultado | Evidência |
|---|---|---|
| Percorrer o 4×4 do início ao objetivo sem intervenção | Aprovado nos dois desenhos | Tentativas 56, 57, 60, 61 e 64 (primeiro desenho, de 21,8 s a 22,9 s) e 68 (segundo desenho, 31,2 s), todas com "Desafio cumprido: SIM" |
| Tempo registrado, com limite de 10 minutos | Aprovado | Coluna "Tempo final" do histórico; o cronômetro do dashboard para em 10:00 |
| Encerrar como "Não concluída" ao esgotar o tempo | Aprovado | Tentativas 47 (10:00,541) e 66 (10:00,608) |

**Problemas encontrados e correções no firmware.**

| Problema | Correção |
|---|---|
| Robô preso em quinas de parede | Desvio de quina (afasta-se 10° de uma parede lateral a menos de 115 mm, com o outro lado livre) e ré curta antes do giro |
| Robô parava antes do centro da última célula | Ajuste de chegada pelo sensor frontal, com teto maior na última célula antes da borda |
| Abertura lateral lida como parede (os sensores laterais ficam na diagonal e batem na quina vizinha) | Perfil das leituras laterais durante o avanço: o lado é livre se ler pelo menos 190 mm em 4 amostras seguidas |
| Ré que não andava encerrava a corrida | O ciclo segue para perceber e girar |
| Velocidade sempre 0 no dashboard | Velocidade real calculada pelo deslocamento das rodas, a cada 1 s |

**Limitações.** As conclusões vieram depois de várias tentativas de ajuste; ainda não há uma série de repetições seguidas, por labirinto, com o firmware final. O primeiro desenho não foi repetido com o limiar final de abertura (190 mm). A "Nota" do dashboard sai 0 porque as tentativas de teste passaram de 3. Os labirintos 8×4 e 12×4 não foram montados (custo e transporte).

### 5.5 Ponta a ponta: robô, banco e dashboard

**Procedimento.** Durante as corridas da 5.4, conferir no dashboard ao vivo a chegada da telemetria e dos logs e, depois de cada corrida, o registro no histórico.

| Dado ou função exigida no tema | Onde aparece | Resultado |
|---|---|---|
| Tipo do labirinto | Painel ao vivo e histórico | Aprovado: o robô informa o tamanho que descobriu e a corrida fica com o labirinto 4×4 |
| Trajeto no labirinto | Painel ao vivo e detalhe da corrida no histórico | Aprovado para o trajeto; o mapa de paredes não ficou gravado no histórico (ver 5.6) |
| Velocidade média | Painel ao vivo e histórico | Aprovado com o firmware que envia a velocidade real (ex.: 0,07 m/s, pico 0,16 m/s) |
| Tempo de conclusão | Painel ao vivo e histórico | Aprovado (ex.: 22,830 s) |
| Desafio cumprido (S/N) | Histórico | Aprovado |
| Consumo de bateria | Painel ao vivo e histórico | Campo exibido, mas com valor errado: 12,7 V e 100% numa LiPo 2S (máximo de 8,4 V). Falta corrigir a conversão do ADC no GPIO34 |
| Consulta por um labirinto ou por todos | Filtro do histórico | Aprovado (5.9) |

**Perda e duplicação de amostras.** No console, a numeração das amostras seguiu consecutiva (por exemplo, 181 a 190 e 387 a 391 na mesma sessão). Em 30/11/2026, a conferência foi feita no banco: lidas as tabelas `corridas` e `telemetria` (só leitura, com a chave pública do painel), contando por corrida as amostras, os números de sequência distintos e as lacunas, como na consulta abaixo. Sem duplicatas: `amostras = distintas`; sem lacunas: `lacunas = 0`. O buffer e o reenvio já tinham sido aprovados com queda real de Wi-Fi na 5.2.

**Resultado:** 56 corridas com telemetria, com 8.711 amostras no total, **nenhuma amostra duplicada e nenhuma lacuna** em nenhuma delas. As corridas concluídas:

| Corrida | Tentativa | Tempo final | Amostras | Sequência | Duplicadas | Lacunas |
|:---:|:---:|---:|---:|:---:|:---:|:---:|
| 9 | 3ª | 70,1 s | 8 | 1 a 8 | 0 | 0 |
| 62 | 56ª | 21,8 s | 49 | 1 a 49 | 0 | 0 |
| 63 | 57ª | 22,9 s | 90 | 1 a 90 | 0 | 0 |
| 66 | 60ª | 22,9 s | 29 | 1 a 29 | 0 | 0 |
| 67 | 61ª | 21,8 s | 42 | 1 a 42 | 0 | 0 |
| 70 | 64ª | 22,8 s | 67 | 1 a 67 | 0 | 0 |
| 74 | 68ª | 31,2 s | 32 | 1 a 32 | 0 | 0 |
| 75 | 69ª | 8,3 s | 10 | 1 a 10 | 0 | 0 |
| 77 | 71ª | 13,5 s | 15 | 1 a 15 | 0 | 0 |
| 79 | 73ª | 29,1 s | 29 | 1 a 29 | 0 | 0 |
| 80 | 74ª | 30,1 s | 40 | 1 a 40 | 0 | 0 |
| 86 | 80ª | 269,6 s | 323 | 1 a 323 | 0 | 0 |
| 88 | 82ª | 41,6 s | 78 | 1 a 78 | 0 | 0 |
| 90 | 84ª | 29,1 s | 98 | 1 a 98 | 0 | 0 |
| 92 | 86ª | 30,2 s | 50 | 1 a 50 | 0 | 0 |

```sql
select count(*) as amostras,
       count(distinct numero_sequencia) as distintas,
       max(numero_sequencia) - min(numero_sequencia) + 1 - count(distinct numero_sequencia) as lacunas
from telemetria
where corrida_id = ID_DA_CORRIDA;
```

### 5.6 Mapeamento de um labirinto com becos e entradas laterais

O robô guarda as leituras laterais durante cada avanço e marca o lado como livre quando lê pelo menos 190 mm em 4 amostras seguidas. No labirinto de teste, as paredes laterais leram de 105 a 146 mm e as aberturas, de 200 a 237 mm. Quando o mapa fecha sem caminho para o objetivo, o robô o reinicia (até 3 vezes), mantendo a posição; foi o que aconteceu antes do ajuste das aberturas. No segundo desenho, depois do ajuste, as entradas laterais da 2ª e da 3ª célula do corredor e o beco sem saída foram mapeados e o robô chegou ao objetivo sem reiniciar o mapa.

**Pendência.** As corridas consultadas no histórico em 22/11 (5.9) não tinham o mapa de paredes gravado: a tabela `mapa_celulas` estava vazia para elas, e o detalhe mostra só o trajeto.

### 5.7 Integração dos motores de tração

Fecha a pendência `#483` da `5.1`, validando o acionamento conjunto dos dois micromotores N20 pelo `DRV8833` na `ESP32 DevKit V1` com bateria LiPo 2S embarcada. Detalhes em [7.5.3 Integração dos motores de tração](integracao/integracao-motores.md).

* **Elétrica e pinagem:** `VM` em $6{,}0\text{ V}$ na protoboard (`5.1`) / $6{,}6\text{ V}$ na PCB (`5.3`), `nSLEEP` em $3{,}3\text{ V}$; motor esquerdo em `GPIO 25/26` (`IN1/IN2`) e direito em `GPIO 27/14` (`IN3/IN4`, invertido por software; Rev 2.1 prevê `GPIO 13`, firmware usa `GPIO 14` com freio na 1ª linha do `setup()`).
* **PWM e proteção:** $20\text{ kHz}$, $10\text{ bits}$, zona morta em $60\%$, limite em $80\%$, freio ativo em $100\%$ e travas de segurança (`#50` boot I²C, `#341` motor travado em $500\text{ ms}$, `#241` falha I²C).
* **Ensaio autônomo (19/11/2026):** sem cabo USB, o robô executou avanço reto (`00:00–00:02`), giro diferencial contínuo no próprio eixo (`00:04–00:13`) e parada limpa sem *brownout*. Vídeo: [`docs/videos/integracao-motores.mp4`](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/blob/documentacao/docs/videos/integracao-motores.mp4).
* **Pista 4×4 (`main` / `#185`):** corridas autônomas concluídas nos dois desenhos de labirinto ($21{,}8\text{ s}$–$22{,}9\text{ s}$ no 1º; $31{,}2\text{ s}$ no 2º), após ajustes de desvio de quina, recuo antes do giro ($45\text{ mm}$), parada frontal ($105\text{ mm}$), tratamento de ré e cálculo da velocidade real pelas rodas.

### 5.8 Largada e parada remotas pelo dashboard

O robô não tem botão de largada: a chave geral liga a energia direto da bateria. O operador dá a largada pelo botão INICIAR do dashboard, que grava o comando no Supabase; o robô busca o comando por HTTPS e o executa, e os eventos voltam ao dashboard como logs. Nas corridas da 5.4, a largada foi sempre dada assim, sem tocar no robô. Os logs da corrida 70 registram, no mesmo segundo, "Comando do painel recebido (comando=iniciar)", "Largada pedida", "Largada liberada: o robô começou" e o início da navegação. Para parar, há o botão do painel (até 1,5 s mais a chamada HTTPS), o console remoto (comando `X`) e a chave geral.

### 5.9 Consulta das corridas concluídas no dashboard

**Procedimento.** Com o robô desligado, abrir o histórico com os dados reais do banco (70 corridas), filtrar por labirinto e abrir corridas concluídas e não concluídas.

**Resultados.**

- A corrida 70 (concluída, 22,830 s) abriu com o trajeto da largada ao objetivo, a reprodução do trajeto, o gráfico de velocidade × tempo (até 23 s), a velocidade média de 0,07 m/s, o pico de 0,16 m/s e os logs do robô.
- A corrida 66 (não concluída, 10:00,608) abriu com o trajeto parcial, o gráfico de 0 a 601 s e os logs da calibração.
- Trocar o filtro de labirinto fecha o detalhe de uma corrida de outro labirinto.

**Falhas encontradas.**

1. A velocidade média aparecia como 0,00 m/s numa corrida em que o robô andou pouco e ficou parado até o tempo esgotar. Foi corrigido no PR #559: um valor positivo menor que 0,01 m/s aparece como "< 0.01 m/s", e sem dado aparece "—".
2. O mapa de paredes não está gravado para essas corridas (ver 5.6).
3. A bateria aparece com 12,7 V e 100% (ver 5.5).

**Testes automatizados.** 184 testes do frontend passando, com o Supabase simulado: cálculo da velocidade pela distância, detalhe da corrida, corrida sem telemetria ou sem logs, falhas de leitura e filtro.

### 5.10 Regressão da versão da APT (`apt-v1`)

**Procedimento.** Em 30/11/2026, na `main` atualizada (commit `38cd9fb`, depois dos PRs #574 e #575), foram rodados os mesmos comandos do CI:

| Parte | Comando | Resultado |
|---|---|---|
| Firmware, testes nativos | `pio test -e native` | 847 de 847 passaram |
| Firmware, compilação | `pio run -e <ambiente>` nos 6 ambientes da placa (robô, robô por OTA, largada fixa por OTA e 3 bancadas) | Todos compilaram |
| Memória do robô | Saída do `pio run -e esp32_devkit` | RAM 36,1% (118 248 de 327 680 bytes); Flash 81,7% (1 070 669 de 1 310 720 bytes), abaixo da meta de 85% |
| Scripts de bancada | `python -m unittest discover -s scripts/testes` | 73 de 73 passaram |
| Backend | `npm run test:cobertura` | 145 de 145 passaram; 99,9% de cobertura de linhas |
| Frontend | `npm run test:cobertura` e `npm run build` | 187 de 187 passaram; 95,5% de cobertura de linhas; build sem erros |

A cobertura do firmware (mínimo de 80%) e o `deno check` das Edge Functions passaram no CI do GitHub no PR #574, que gerou esse commit.

**Versão marcada.** A tag `apt-v1` aponta para o commit `38cd9fb`. O README do firmware explica como gravar essa versão no robô (pelo cabo ou pelo Wi-Fi).

**Ensaio geral.** A issue previa 3 corridas seguidas, no 4×4, no 8×4 e no 12×4. Como só o labirinto 4×4 foi construído (os de 8×4 e 12×4 foram descartados por custo e transporte, teste de estrutura 1.22), o ensaio geral da APT é feito no 4×4, com a versão `apt-v1` gravada.

### 5.11 Colisão e recuperação no labirinto físico

**Objetivo.** Verificar no labirinto 4×4 físico o tratamento de colisões (RF12, [#15](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/15)) e a recuperação de impacto (RF17, [#29](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/29)). Até aqui, os dois só tinham sido testados no robô simulado (#191 e #192). Issue [#525](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/525).

**Procedimento.** Não houve sessão de teste com colisões provocadas. Os dados são os logs do robô (tabela `logs_robo`, os mesmos do painel "Controle e logs do robô") das corridas de 27/11 a 01/12/2026 no labirinto 4×4 de testes que tiveram colisão, motor travado ou patinagem: corridas 81 a 110, tentativas 75 a 104, com o firmware da `main` desses dias. A corrida 105 ficou de fora, porque juntou várias tentativas numa só corrida. Os números abaixo foram contados nestes arquivos:

- [`525-colisoes.txt`](integracao/dados/525-colisoes.txt): log das 12 corridas, sem as linhas de I²C, em horário de Brasília.
- [`525-colisoes.csv`](integracao/dados/525-colisoes.csv): uma linha por colisão, com a última leitura dos ToF antes dela e o que o robô fez depois.
- [`525-paradas-frontais.csv`](integracao/dados/525-paradas-frontais.csv): uma linha por parada diante de parede logo depois de um avanço.

**O que o firmware faz.** Uma colisão é um impacto acima de 2200 mg no acelerômetro ou um robô preso: motor com potência e ToF frontal parado. Depois dela, o robô recua de 10 a 40 mm e percebe as paredes de novo. Na 5ª colisão seguida sem concluir uma célula, a corrida termina em falha (`colisoes_seguidas`). O sensor frontal fica a 50 mm do centro do robô, e a parede da frente fica a 84 mm do centro da célula. Com o robô centrado, a leitura é de cerca de 34 mm; encostado na parede, perto de 0.

**Resultado por critério da issue.**

| Critério | Resultado | Evidência |
|---|---|---|
| 10 passagens por corredor começando fora do centro, sem encostar | Não executado | Não houve passagens com o robô posto fora do centro de propósito |
| 10 aproximações da parede da frente, parando antes de encostar | Aprovado | 36 paradas diante da parede em 8 corridas, com o ToF frontal de 33 a 66 mm (mediana de 47 mm). Nenhuma abaixo de 30 mm |
| 5 batidas: o robô recua, retoma a exploração e o mapa continua igual | Parcial | Sem batidas provocadas. Das 41 colisões reais, em 35 o robô recuou e voltou a perceber; 5 foram a 5ª colisão seguida, que encerra a corrida; 1 ficou sem registro (o log da corrida 81 termina nela). O único impacto (corrida 102, 2269 mg) foi recuperado, e a corrida chegou ao objetivo. O mapa não foi comparado antes e depois: nas corridas 82 e 91 ele foi reiniciado poucos segundos depois de uma colisão |
| Falhas registradas com o log e a causa provável | Aprovado | Tabela de falhas abaixo |
| Resultado registrado em `integracao.md`, com data, procedimento, valores e fotos ou log | Aprovado | Esta seção e os arquivos de dados acima. Sem fotos ou vídeos |

**Corridas analisadas.**

| Corrida (tentativa) | Data | No banco | Colisões | Recuperadas | Motor travado | Desfecho no log |
|---|---|---|:-:|:-:|:-:|---|
| 81 (75ª) | 27/11 | Em andamento | 2 | 1 | 2 | O log termina na 2ª colisão |
| 82 (76ª) | 27/11 | Em andamento | 7 | 6 | 5 | Três largadas: falha `tempo_esgotado` na 1ª e `colisoes_seguidas` na 2ª. O mapa foi reiniciado 3 vezes |
| 83 (77ª) | 27/11 | Em andamento | 3 | 3 | 2 | O log termina com o robô explorando |
| 86 (80ª) | 29/11 | Concluída (269,6 s) | 5 | 4 | 1 | Falha `colisoes_seguidas` 30 s depois da largada, sem movimento até o encerramento |
| 88 (82ª) | 29/11 | Concluída (41,6 s) | 2 | 2 | 1 | Duas colisões depois de 9 células; o robô seguiu até o objetivo |
| 89 (83ª) | 29/11 | Em andamento | 5 | 4 | 3 | Falha `colisoes_seguidas` |
| 91 (85ª) | 29/11 | Não concluída | 2 | 2 | 0 | Mapa reiniciado 2 vezes depois da 1ª colisão; corrida parada pelo painel |
| 97 (91ª) | 01/12 | Não concluída | 2 | 2 | 2 | Falha `celula_fora_do_mapa` 5 s depois da 2ª colisão |
| 100 (94ª) | 01/12 | Não concluída | 5 | 4 | 4 | Falha `colisoes_seguidas` |
| 102 (96ª) | 01/12 | Concluída (16,6 s) | 3 | 3 | 1 | Impacto de 2269 mg depois de 2 células, recuperado; o robô seguiu até o objetivo |
| 110 (104ª) | 01/12 | Em andamento | 5 | 4 | 0 | Falha `colisoes_seguidas` |
| **Total** | | | **41** | **35** | **21** | |

**Falhas e causas prováveis.**

| Falha | Corridas | O que o log mostra | Causa provável |
|---|---|---|---|
| `colisoes_seguidas` | 82, 86, 89, 100 e 110 | Cinco colisões de robô preso seguidas, sem concluir célula. Nas 41 colisões, a última leitura antes delas mostrava a frente livre (mediana de 131 mm; 28 acima de 100 mm) e um dos lados perto da parede (mediana de 63 mm) | Robô preso em quina: o canto do chassi prende na quina ao girar ou avançar, as rodas patinam e o ToF frontal não muda |
| `celula_fora_do_mapa` | 97 | Depois de 2 colisões, a odometria marcava 699 mm a leste com o robô na coluna 0 | Posição perdida: as rodas girando com o robô preso provavelmente contaram como deslocamento |
| `tempo_esgotado` | 82 | Um avanço começou e não terminou em 9 s, depois de uma colisão com patinagem | Robô preso sem que a colisão fosse detectada de novo |
| Mapa reiniciado sem caminho | 82 e 91 | O aviso `mapa_reiniciado_sem_caminho` veio poucos segundos depois de uma colisão. Na 82, logo depois da 1ª colisão, a posição saltou da linha 1 para a linha 3 | Paredes ou posição registradas erradas durante a recuperação |

**Limitações e pendências.**

- Os critérios das passagens começando fora do centro e das 5 batidas provocadas, com o mapa comparado antes e depois (comando `M` do console), não foram executados. Para fechá-los, basta repetir o teste com o roteiro da issue, com o robô na versão corrigida.
- A corrida 86 aparece como concluída no banco, mas o log mostra falha (ver "Problemas encontrados na integração").
- A corrida 107, também do período, ficou de fora: não teve colisão, e o objetivo foi dado como alcançado no fim do corredor de largada.

### 5.12 Latência da telemetria (RNF05)

**Método.** O robô não tem relógio de parede (sem NTP): cada amostra leva `tempo_decorrido`, o tempo da corrida pelo relógio do robô, e o banco carimba `timestamp` ao gravá-la. Em cada corrida, `(timestamp − tempo_decorrido)` menos o menor valor da corrida é quanto a amostra levou do robô ao banco **a mais** que a mais rápida (atraso relativo). Os dados são os registros da tabela `telemetria` das corridas com o robô.

**Resultado (robô → banco).** 2029 amostras em 26 corridas reais com o robô, de 21/11 a 01/12/2026: mediana **0,09 s**, P95 **0,56 s**, máximo 8,04 s; **98,8% abaixo de 2 s** (meta: 95%, com pelo menos 50 amostras). Ficaram de fora a corrida 9 (simulação) e as corridas 17 e 18, em que as amostras chegaram em lotes de cerca de 100, minutos depois, provavelmente após uma queda de rede (a causa não ficou registrada): o buffer do robô guardou e reenviou tudo, mas a exibição ao vivo atrasou nesses casos.

| corrida | amostras | mediana (s) | P95 (s) | máximo (s) | acima de 2 s |
|---:|---:|---:|---:|---:|---:|
| 53 | 578 | 0,11 | 1,32 | 8,04 | 20 |
| 62 | 21 | 0,06 | 0,29 | 0,65 | 0 |
| 63 | 22 | 0,09 | 0,24 | 0,25 | 0 |
| 66 | 22 | 0,06 | 0,15 | 0,38 | 0 |
| 67 | 21 | 0,08 | 0,20 | 0,22 | 0 |
| 70 | 22 | 0,07 | 0,15 | 0,15 | 0 |
| 72 | 579 | 0,07 | 0,26 | 2,80 | 2 |
| 74 | 30 | 0,10 | 0,24 | 0,61 | 0 |
| 75 | 8 | 0,05 | 0,36 | 0,36 | 0 |
| 77 | 13 | 0,07 | 0,29 | 0,29 | 0 |
| 79 | 28 | 0,10 | 0,59 | 0,65 | 0 |
| 80 | 29 | 0,15 | 0,42 | 0,51 | 0 |
| 86 | 260 | 0,07 | 0,17 | 0,90 | 0 |
| 87 | 20 | 0,07 | 0,14 | 0,16 | 0 |
| 88 | 40 | 0,05 | 0,46 | 1,50 | 0 |
| 90 | 28 | 0,07 | 0,11 | 0,18 | 0 |
| 91 | 26 | 0,08 | 1,20 | 1,22 | 0 |
| 92 | 29 | 0,07 | 0,29 | 0,83 | 0 |
| 97 | 21 | 0,36 | 1,57 | 2,61 | 1 |
| 98 | 31 | 0,33 | 0,79 | 0,94 | 0 |
| 99 | 15 | 0,22 | 1,16 | 1,16 | 0 |
| 100 | 55 | 0,22 | 1,65 | 2,85 | 2 |
| 101 | 32 | 0,21 | 0,67 | 0,76 | 0 |
| 102 | 16 | 0,30 | 0,67 | 0,67 | 0 |
| 103 | 47 | 0,15 | 0,60 | 0,69 | 0 |
| 108 | 36 | 0,26 | 0,72 | 0,84 | 0 |

Os atrasos acima de 2 s aparecem em picos isolados (corridas 53, 72, 97 e 100), possivelmente por retransmissão na rede do hotspot (causa não confirmada).

**Trecho banco → tela.** Não foi medido: o dashboard não registra a hora em que exibe cada amostra.

### 5.13 Tempo de inicialização e autocalibração (RNF08 e RNF09)

**Objetivo.** Medir no robô físico o tempo da rotina de autocalibração dos sensores (RNF08, [#26](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/26), meta de até 1 s; RF13, [#16](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/16)) e o tempo de inicialização até o robô ficar pronto para a largada (RNF09, [#27](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/27), meta de até 2 s). Issue [#526](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/526).

**Procedimento.** Os dados vêm de duas fontes, cobrindo o período de 27/11/2026 a 01/12/2026 (horários em BRT, UTC-3):

1. **Logs do painel (`logs_robo` do Supabase):** 24 boots registrados em corridas e testes com o robô, contendo os eventos de inicialização da IMU (`imu_iniciada` ou `falha_imu`), autocalibração (`calibracao` com `duracao_ms`, `no_prazo` e `estado`), calibração posterior do giroscópio (`giroscopio_calibrado`) e liberação para largada (`aguardando_largada`).
2. **Relatório de boot pela serial e pelo telnet (comando `B`):** 5 capturas gravadas na sessão de 01/12/2026 (`serial_boot.log`, `serial_boot_1.log`, `serial_boot_2.log`, `serial_envio.log` e `serial_boot_3.log`) com `boot_ms` e `ok`, além de 4 leituras adicionais de `boot_ms` observadas na mesma sessão sem arquivo salvo.

Os registros consolidados estão nestes arquivos:

- [`526-boots.txt`](integracao/dados/526-boots.txt): linhas de log dos 24 boots em `logs_robo` e os 5 registros de `boot_ms` gravados na sessão (salvo como `.txt` porque o `.gitignore` ignora `*.log`).
- [`526-boots.csv`](integracao/dados/526-boots.csv): uma linha por boot registrado em `logs_robo`, com data, hora, corrida, estado da IMU, resultado e duração da calibração, calibração do giroscópio e entrada em `aguardando_largada`.

**O que o firmware mede.** No `setup()`, o firmware inicializa os 3 VL53L0X e o barramento I²C, executa o autoteste dos 4 dispositivos (`0x30`, `0x31`, `0x32` e `0x68`) e registra `boot_ms = millis()` no relatório de boot (`prazo_ms = 2000`; ROM e bootloader rodam antes). Em seguida inicia o MPU6050 e, com o autoteste aprovado e a IMU respondendo, executa a `RotinaCalibracao` (orçamento de 1000 ms, 10 amostras dos ToF e 50 do giroscópio a cada 10 ms), emitindo `calibracao` com `duracao_ms`, `no_prazo` e `estado`. Quando essa rotina não conclui com `sucesso`, a tarefa da IMU calibra apenas o giroscópio e o robô entra em `aguardando_largada` com `calibracao=giroscopio`. O script `src/firmware/scripts/medir_inicializacao.py` (PR #579) já consolida esses logs, mas a linha `aguardando_largada` do firmware atual ainda não envia o campo `pronto_ms`.

**Resultado por critério da issue.**

| Critério | Resultado | Evidência |
|---|---|---|
| 10 medições do tempo de autocalibração dos sensores, com média e máximo (meta: até 1 s) | Parcial | 17 boots com registro de `calibracao`: média de **198 ms**, mediana de 141 ms, mínimo de 10 ms e máximo de **716 ms**; `no_prazo = true` em **17 de 17**. **Ressalva:** nenhum boot concluiu a calibração dos ToF como calibrada (9 `desvio_fora_da_faixa`, 6 `recusada_por_movimento`, 2 `falha_sensor`); o robô seguiu só com o giroscópio |
| 10 medições do tempo até "pronto para largada" (meta: até 2 s) | Parcial | 5 relatórios de boot gravados com `boot_ms` entre **321 e 328 ms** (mediana 322 ms), todos com `no_prazo = true`, mais 4 leituras vistas na sessão (329, 368, 387 e 391 ms). O tempo total até `aguardando_largada` não pôde ser medido pelos logs do painel porque todas as linhas do boot chegam num único lote com o mesmo carimbo de hora |
| Se passar da meta, causa identificada e ajuste feito no firmware ou proposta registrada | Aprovado (propostas registradas) | Nenhuma medição normal passou da meta (os 2 casos acima de 2 s em 01/12 ocorreram após `falha_imu` com reinício do I²C). Causas das falhas da calibração dos ToF, da `falha_imu` e proposta de medição direta com `pronto_ms` registradas abaixo |
| Resultado registrado em `docs/07-testes/integracao.md`, com data, procedimento, valores e fotos ou log | Aprovado | Esta seção, [`526-boots.txt`](integracao/dados/526-boots.txt) e [`526-boots.csv`](integracao/dados/526-boots.csv) |

**Autocalibração dos sensores (RNF08 · meta: até 1 s).**

| Medida | Valor | Observação |
|---|---:|---|
| Boots registrados no período | 24 | 27/11 a 01/12/2026 (`logs_robo`) |
| Boots com registro de `calibracao` | 17 | Os outros 7 tiveram `falha_imu` no boot e pularam a rotina |
| Média (`duracao_ms`) | 198 ms | Valor exato: 197,6 ms |
| Mediana (`duracao_ms`) | 141 ms | — |
| Mínimo / Máximo (`duracao_ms`) | 10 ms / 716 ms | 716 ms nos 2 boots com `largada_em_qualquer_celula` (corridas 105 e 107) |
| Dentro da meta (`no_prazo = true`) | 17 / 17 (100%) | Todos abaixo de 1000 ms |

Distribuição do estado final da calibração nos 17 boots:

| Estado de `calibracao` | Ocorrências | Durações observadas (ms) | Efeito no robô |
|---|---:|---|---|
| `desvio_fora_da_faixa` | 9 | 141 a 157 | Descarta correção dos ToF; tarefa da IMU calibra só o giroscópio |
| `recusada_por_movimento` | 6 | 141 a 149 (4 boots); 716 (2 boots) | Descarta calibração do boot; tarefa da IMU calibra só o giroscópio |
| `falha_sensor` | 2 | 10 e 56 | Leitura da IMU falhou na rotina; tarefa da IMU calibra só o giroscópio |
| `sucesso` (calibrado) | **0** | — | **Nenhum boot terminou com os ToF calibrados** |

**Ressalva importante:** o tempo de execução cumpre a meta de 1 s em todos os 17 boots, mas o resultado não pode ser tratado como sucesso pleno do RNF08 nem do RF13 porque em nenhum boot a calibração dos ToF foi aceita. Nos 14 boots do período que chegaram a `aguardando_largada` (12 dos 17 acima e 2 recuperados após `falha_imu`), o robô entrou em espera com `calibracao=giroscopio`.

**Boot até o autoteste (`boot_ms`) e tempo até `aguardando_largada` (RNF09 · meta: até 2 s).**

| Captura (sessão 01/12/2026) | `boot_ms` (ms) | `ok` (autoteste) | `prazo_ms` (ms) | Dentro da meta |
|---|---:|:---:|---:|:---:|
| `serial_boot.log` | 321 | `false` | 2000 | sim |
| `serial_boot_1.log` | 321 | `false` | 2000 | sim |
| `serial_boot_2.log` | 322 | `false` | 2000 | sim |
| `serial_envio.log` | 322 | `true` | 2000 | sim |
| `serial_boot_3.log` | 328 | `false` | 2000 | sim |

Resumo dos 5 arquivos gravados: mínimo **321 ms**, mediana **322 ms**, máximo **328 ms**, todos com `no_prazo = true`. Quatro outras leituras de `boot_ms` vistas na mesma sessão, sem arquivo guardado, deram **329, 368, 387 e 391 ms** — todas abaixo de 2000 ms.

Sobre o tempo total até `aguardando_largada`:

- Nos boots normais, todas as linhas enviadas ao painel (`imu_iniciada`, `calibracao`, `giroscopio_calibrado`, `aguardando_largada` e `wifi_conectado`) chegam em um único lote HTTP e recebem o mesmo carimbo de hora no banco, impedindo medir o intervalo em segundos ou milissegundos pelo `logs_robo`.
- Diferenças de carimbo de hora só apareceram em dois boots de 01/12/2026 em que o MPU6050 falhou na partida e precisou de reinício do I²C: `16:14:47 → 16:14:53` (≈ 5,8 s, corrida 95) e `16:55:55 → 16:55:57` (≈ 2,3 s, corrida 97), ambos horários em BRT. Por envolverem recuperação de falha I²C, esses dois casos não representam o boot normal.

**Falhas observadas, causas e propostas de ajuste.**

| Achado | Frequência | Causa identificada ou hipótese | Ajuste / proposta registrada |
|---|---|---|---|
| `desvio_fora_da_faixa` na autocalibração | 9 de 17 boots | Em `ConfiguracaoCalibracao.h`, `REFERENCIAS_TOF_NA_LARGADA` espera 54 mm nas duas laterais (com `DESVIO_MAXIMO_TOF_MM = 30 mm`), assumindo sensores a 90°; no robô real os ToF laterais ficam na diagonal (~45°) e leem ~105 a 175 mm na parede | Ajustar a referência lateral para a leitura nominal na diagonal na célula oficial de partida (ou restringir a rotina do boot ao giroscópio quando não houver referência física fixa para os ToF) |
| `recusada_por_movimento` na autocalibração | 6 de 17 boots | Oscilação acima de 8 mm nos ToF (4 boots, 141–149 ms) ou acima de 5 °/s no giroscópio nos 2 boots de `largada_em_qualquer_celula` (716 ms), geralmente ao acionar a chave geral com o robô na mão | Manter o robô imóvel no piso ao ligar ou adicionar uma pequena espera de estabilização antes da coleta |
| `falha_imu` no boot e `falha_sensor` na calibração | 7 de 24 boots (`falha_imu`), incluindo 4 reinícios seguidos pela USB em 01/12; 2 de 17 (`falha_sensor`) | O MPU6050 não respondeu no boot e voltou depois de um reinício do I²C. Hipótese em investigação (não confirmada): mau contato no módulo ou nos fios | Inspecionar soldas, pinos e cabos do MPU6050 no barramento I²C antes da nova rodada de testes |
| Tempo até `aguardando_largada` não medido nos logs do painel | Todos os boots normais | As linhas do boot são enviadas juntas em um único lote ao Supabase e o firmware ainda não inclui `pronto_ms` na linha `aguardando_largada` | Emitir `"pronto_ms": millis()` na linha `{"status":"aguardando_largada",...}` (campo já lido por `src/firmware/scripts/medir_inicializacao.py`) ou coletar o carimbo de `millis()` na serial em 10 boots |

**Limitações e pendências.**

- **Autocalibração dos ToF (RNF08 / RF13):** falta corrigir a referência dos ToF na calibração do boot e repetir a série de 10 boots até confirmar `estado=sucesso` dentro de 1 s.
- **Pronto para a largada (RNF09):** falta medir diretamente o instante de `aguardando_largada` (com `pronto_ms` no log do firmware ou `millis()` na serial) em 10 boots seguidos sem falha de IMU, com o robô alimentado apenas pela bateria.
- **Confiabilidade da IMU no boot:** a causa das falhas recorrentes do MPU6050 (`falha_imu`, 7/24 boots e 4/4 nos reinícios pela USB em 01/12) segue em investigação.
