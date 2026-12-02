**Requisitos Funcionais (RF)**

| ID | Nome do Requisito | Descrição | Prioridade | Responsáveis | Link Github Projects |
| :---: | :---- | :---- | :---: | :---- | :---- |
| 1 | Navegação pelo labirinto | O micromouse deve ser capaz de percorrer o labirinto da posição inicial à final. | Must have | Paulo Henrique | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/3 |
| 2 | Reconhecimento de ambiente | O sistema deve ser capaz de identificar os diferentes elementos físicos presentes no labirinto (paredes, piso). | Must have | Daniel Rodrigues | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/5 |
| 3 | Construção do mapa do labirinto | O sistema deve ser capaz de construir o mapa quadriculado do labirinto baseado no percurso feito pelo micromouse. | Must have | Daniel Rodrigues&nbsp; | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/6 |
| 4 | Armazenamento do mapa labirinto | O sistema deve ser capaz de armazenar o mapa quadriculado do labirinto. | Must have | Paulo Henrique | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/7 |
| 5 | Localização do robô | O sistema deve ser capaz de identificar a posição atual do micromouse no labirinto (odometria). | Must have | Ana Carolina | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/8 |
| 6 | Percurso do robô | O sistema deve ser capaz de exibir o percurso feito pelo micromouse no labirinto. | Should have | Cláudio Henrique | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/9 |
| 7 | Detecção do objetivo | O sistema deve ser capaz de identificar quando o robô alcançou a célula de destino (canto oposto ao início). | Must have | Eduardo Viana | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/10 |
| 8 | Telemetria em tempo real | O sistema deve ser capaz de exibir, em tempo real, os dados de telemetria do micromouse. | Must have | Marllon Fausto | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/11 |
| 9 | Armazenamento em banco de dados | O sistema deve ser capaz de armazenar os dados de telemetria para consulta posterior. | Must have | Cláudio Henrique | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/12 |
| 10 | Consulta de todos os labirintos | O sistema deve ser capaz de exibir os dados de todos os labirintos percorridos. | Should have | Aline Rodrigues&nbsp; | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/13 |
| 11 | Sobrepujar condições do solo | O sistema deve ser capaz de superar obstáculos irregulares no solo ao percorrer o labirinto. | Should have | Giovanna Santos, Eduardo Gaspar | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/14 |
| 12 | Tratamento de colisões | O sistema deve ser capaz de evitar colisões entre o micromouse e as paredes do labirinto | Must have | Giovanna Santos, Eduardo Gaspar | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/15 |
| 13 | Calibração de Hardware | O sistema deve executar uma rotina de auto calibração dos sensores de distância e inerciais antes de iniciar o deslocamento na pista. | Must have | Elias | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/16 |
| 14 | Dashboard de Telemetria | O sistema web deve renderizar uma interface visual contendo o mapa bidimensional, trajeto, velocidade média e consumo de bateria. | Must have | Bruno Duarte, Rafael Lima | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/17 |
| 15 | Gestão de Corridas | O sistema deve registrar cada tentativa de resolução no banco de dados com um identificador único, garantindo a filtragem por tipo de labirinto (4x4, 8x4, 12x4). | Must have | Cláudio Henrique | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/18 |
| 16 | Estabilização de telemetria | O sistema deve possuir um buffer para garantir que não irá perder os dados caso haja interrupções na conexão. | Must have | Elias | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/28 |
| 17 | Recuperação de Impacto | O sistema deve se recuperar de possíveis colisões, retornando a exploração do labirinto sem perder o mapeamento dos caminhos e de toda a rota que já capturou | Should have | Elias | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/29 |

&nbsp;

## **Requisitos Não-Funcionais (RNF)**

| ID | Nome do Requisito | Descrição | Prioridade | Responsáveis | Link Github Projects |
| :---: | :---- | :---- | :---: | :---- | :---- |
| 1 | Dimensão máxima | O robô não deve exceder 16,5 cm de comprimento ou largura, sem restrição de altura. | Must have | Ágata, João Artur | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/19 |
| 2 | Modos de locomoção proibidos | O sistema não deve percorrer o labirinto utilizando voo, salto, escalada ou propulsão por combustão/foguete. | Must have | Aline Rodrigues&nbsp; | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/20 |
| 3 | Tempo limite de execução | O robô deve concluir cada labirinto em até 10 minutos. | Must have | Ana Carolina | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/21 |
| 4 | Autonomia de bateria | O micromouse deve possuir bateria suficiente para completar os 3 labirintos consecutivamente. | Should have | Paulo Henrique | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/22 |
| 5 | Latência da telemetria | O sistema web deve atualizar os dados de telemetria exibidos em até 2 segundos após a leitura do sensor correspondente. | Should have | Eduardo Viana | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/23 |
| 6 | Resistência Mecânica | A estrutura do micromouse deve suportar os diferentes esforços e colisões sem prejudicar seu funcionamento. |  | Ana Carolina Nunes, Letícia | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/24 |
| 7 | Autonomia do sistema | O micromouse deve tomar decisões e agir de forma unicamente autônoma para percorrer o labirinto do início ao fim. | Must have | Bruno Duarte | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/25 |
| 8 | Inicialização de Hardware | O sistema dever capaz de se auto-calibrar seus componentes mecânicos em até 1 segundo. | Must have | Elias | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/26 |
| 9 | Inicialização de software | O sistema deve inicializar e estar pronto para iniciar o desafio em até 2 seg | Should Have | Rafael Lima | https://github.com/fcte-pi1/2026\_2\_PI1\_Grupo01\_Hilmer/issues/27 |

&nbsp;

## Verificação dos requisitos

Situação de cada requisito em 30/11/2026, com o teste que o comprova. **Atendido**: comprovado por teste registrado. **Em verificação**: implementado, falta o teste citado. **Em andamento**: falta medir ou implementar.

### Requisitos funcionais

| ID | Requisito | Situação | Evidência | Falta |
| :---: | :--- | :---: | :--- | :--- |
| RF01 | Navegação pelo labirinto ([#3](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/3)) | Atendido | Corridas autônomas concluídas no labirinto 4×4, nos dois desenhos: de 21,8 s a 22,9 s e 31,2 s ([teste 5.4](07-testes/integracao.md)) | — |
| RF02 | Reconhecimento de ambiente ([#5](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/5)) | Atendido | Paredes e aberturas reconhecidas pelos 3 VL53L0X durante a corrida, com o mapa completo até o objetivo ([teste 5.6](07-testes/integracao.md)); calibração dos sensores nos [testes 3.7 e 3.8](07-testes/hardware.md) | — |
| RF03 | Construção do mapa do labirinto ([#6](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/6)) | Atendido | Mapa montado pelo robô durante a corrida ([teste 5.6](07-testes/integracao.md)) e módulo M3 aprovado ([testes de software](07-testes/software.md)) | Mapa gravado no histórico: PR #574 |
| RF04 | Armazenamento do mapa labirinto ([#7](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/7)) | Atendido | Módulo M3 (estrutura, JSON e armazenamento do mapa) aprovado ([testes de software](07-testes/software.md)) | — |
| RF05 | Localização do robô ([#8](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/8)) | Atendido | Posição pelos encoders (73 µm por pulso, 1803 pulsos por 90°) e pela IMU no robô real; corridas concluídas ([testes 5.4 e 5.7](07-testes/integracao.md)) | — |
| RF06 | Percurso do robô ([#9](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/9)) | Atendido | Trajeto ao vivo e no detalhe da corrida no histórico ([teste 5.5](07-testes/integracao.md)) | — |
| RF07 | Detecção do objetivo ([#10](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/10)) | Atendido | O robô para na célula do objetivo e a corrida é registrada com "Desafio cumprido: SIM" ([teste 5.4](07-testes/integracao.md)) | — |
| RF08 | Telemetria em tempo real ([#11](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/11)) | Atendido | Telemetria do robô real no dashboard em tempo real ([teste 5.5](07-testes/integracao.md)) e envio com queda real de Wi-Fi ([teste 5.2](07-testes/integracao.md)) | — |
| RF09 | Armazenamento em banco de dados ([#12](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/12)) | Atendido | Módulos M10 e M11 (Edge Functions e banco) aprovados ([testes de software](07-testes/software.md)); corridas reais gravadas ([teste 5.5](07-testes/integracao.md)) | — |
| RF10 | Consulta de todos os labirintos ([#13](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/13)) | Atendido | Histórico com filtro por um labirinto ou por todos, módulo M13 ([testes de software](07-testes/software.md)) | — |
| RF11 | Sobrepujar condições do solo ([#14](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/14)) | Atendido | Corridas concluídas no piso do labirinto físico em MDF ([teste 5.4](07-testes/integracao.md)) | — |
| RF12 | Tratamento de colisões ([#15](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/15)) | Em verificação | Detector de colisão e recuo no módulo M6 ([testes de software](07-testes/software.md)) e desvio de quina no robô real ([teste 5.4](07-testes/integracao.md)); no labirinto físico, 36 paradas diante da parede sem encostar e recuo em 35 de 41 colisões ([teste 5.11](07-testes/integracao.md#511-colisao-e-recuperacao-no-labirinto-fisico)) | Passagens começando fora do centro ([#525](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/525)); robô ainda preso em quinas |
| RF13 | Calibração de Hardware ([#16](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/16)) | Em verificação | Giroscópio calibrado antes da largada e parâmetros do robô medidos e aplicados; corridas concluídas ([teste 5.4](07-testes/integracao.md)); rotina de boot medida em 17 boots ([teste 5.13](07-testes/integracao.md#513-tempo-de-inicializacao-e-autocalibracao-rnf08-e-rnf09)) | Nenhum dos 17 boots concluiu a calibração dos ToF como calibrada ([#526](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/526)) |
| RF14 | Dashboard de Telemetria ([#17](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/17)) | Em verificação | Os 6 dados do tema no dashboard; 5 aprovados com o robô real ([teste 5.5](07-testes/integracao.md)) | Bateria com valor correto: PR #575 e conserto do divisor na PCB |
| RF15 | Gestão de Corridas ([#18](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/18)) | Atendido | Cada tentativa gravada com identificador único e filtro por 4×4, 8×4 e 12×4, módulos M10 e M13 ([testes de software](07-testes/software.md)) | — |
| RF16 | Estabilização de telemetria ([#28](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/28)) | Atendido | Buffer e reenvio com queda real de Wi-Fi de 39 s: 239 amostras sem perda e sem duplicata ([teste 5.2](07-testes/integracao.md)) | — |
| RF17 | Recuperação de Impacto ([#29](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/29)) | Em verificação | Detector de impacto calibrado no robô real (limiar de 2200 mg) e recuperação no módulo M6; no labirinto físico, impacto de 2269 mg detectado e recuperado na corrida 102, que chegou ao objetivo ([teste 5.11](07-testes/integracao.md#511-colisao-e-recuperacao-no-labirinto-fisico)) | Batidas provocadas com o mapa comparado antes e depois ([#525](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/525)) |

### Requisitos não funcionais

| ID | Requisito | Situação | Evidência | Falta |
| :---: | :--- | :---: | :--- | :--- |
| RNF01 | Dimensão máxima ([#19](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/19)) | Atendido | 120 × 108,7 mm com as rodas, abaixo de 165 mm ([teste de estrutura 1.8](07-testes/estrutura.md)) | — |
| RNF02 | Modos de locomoção proibidos ([#20](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/20)) | Atendido | Atendido pelo projeto: o robô anda com rodas, movidas por dois motores N20 | — |
| RNF03 | Tempo limite de execução ([#21](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/21)) | Atendido | Corridas concluídas em até 31,2 s; ao passar de 10:00 a corrida é encerrada como não concluída ([teste 5.4](07-testes/integracao.md)) | — |
| RNF04 | Autonomia de bateria ([#22](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/22)) | Atendido | 34 min 49 s de autonomia em bancada ([teste de energia 2.4](07-testes/energia.md)) e corridas no 4×4 com a mesma bateria ([#217](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/217)) | — |
| RNF05 | Latência da telemetria ([#23](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/23)) | Em andamento | Telemetria a 1 Hz chegando ao dashboard em tempo real ([teste 5.5](07-testes/integracao.md)) | Medir a latência ponta a ponta ([#237](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/237)) |
| RNF06 | Resistência Mecânica ([#24](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/24)) | Em verificação | Estrutura usada nas corridas do labirinto 4×4 ([teste 5.4](07-testes/integracao.md)) | Registrar o teste de resistência na inspeção final, até 01/12 ([teste de estrutura 1.23](07-testes/estrutura.md)) |
| RNF07 | Autonomia do sistema ([#25](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/25)) | Atendido | Largada pelo dashboard e nenhum toque no robô até o objetivo ([teste 5.4](07-testes/integracao.md)) | — |
| RNF08 | Inicialização de Hardware ([#26](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/26)) | Em verificação | 17 boots medidos: média de 198 ms, mediana de 141 ms e máximo de 716 ms, 17/17 abaixo de 1 s ([teste 5.13](07-testes/integracao.md#513-tempo-de-inicializacao-e-autocalibracao-rnf08-e-rnf09)) | Nenhum dos 17 boots concluiu a calibração dos ToF com sucesso ([#526](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/526)) |
| RNF09 | Inicialização de software ([#27](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/27)) | Em verificação | Boot do firmware testado no módulo M8; autoteste I²C (`boot_ms`) entre 321 e 328 ms em 5 arquivos gravados e 329 a 391 ms na sessão, abaixo de 2 s ([teste 5.13](07-testes/integracao.md#513-tempo-de-inicializacao-e-autocalibracao-rnf08-e-rnf09)) | Medir o tempo total até `aguardando_largada` via `millis()` na serial ou `pronto_ms` no log ([#526](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/526)) |

