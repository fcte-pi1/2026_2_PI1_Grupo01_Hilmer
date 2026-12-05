# Relatório de encerramento do projeto

**Nome do Projeto:** Desenvolvimento de um Micromouse Autônomo com Sistema de Telemetria  
**Disciplina:** Projeto Integrador de Engenharia 1 (PI1) — FCTE/UnB · 2026/2 · Turma 05 · Grupo 01  
**Orientador:** Prof. Dr. Hilmer Rodrigues Neri  
**Gerência Geral:** Ana Carolina Fialho  
**Período de Execução:** 07/09/2026 a 04/12/2026  

---

## Resumo executivo

O projeto consistiu na concepção, fabricação, integração e validação de um sistema robótico autônomo do tipo **Micromouse**, integrado a uma plataforma web de **telemetria em tempo real e histórico de corridas**, desenvolvido por uma equipe multidisciplinar de 18 discentes das Engenharias Aeroespacial, Eletrônica e de Software ([TAP](../01-tap.md)). O objetivo central foi construir um robô compacto capaz de explorar autonomamente labirintos desconhecidos de células de 180 mm (4 × 4, 8 × 4 e 12 × 4), partindo de um canto e alcançando o canto diametralmente oposto em até 10 minutos sem intervenção humana, transmitindo dados operacionais para supervisão remota e análise pós-corrida.

Para atender aos [requisitos funcionais e não funcionais](../02-requisitos.md) do tema, a arquitetura consolidada do produto reuniu quatro subsistemas integrados:

- **Estrutura e Mecânica ([4.1](../04-projeto-conceitual/estruturas.md)):** Chassi de dois andares com frente arredondada impresso em **PETG** (120 × 108,7 × 81,2 mm com rodas, respeitando o limite máximo de 165 mm do RNF01), interligados por espaçadores de 55 mm, com eixo motriz centralizado (raio de varredura de 72 mm no giro sobre o próprio eixo) e duas esferas de apoio de 3/8" embutidas na base, acompanhado de uma pista física modular 4 × 4 (72 × 72 cm) confeccionada em MDF.
- **Eletrônica e Sensoriamento ([4.3](../04-projeto-conceitual/hardware.md)):** Unidade de controle **ESP32 DevKit V1** operando três sensores de distância por tempo de voo (**VL53L0X**, posicionados na frente e nas diagonais, endereçados individualmente via pinos `XSHUT`) e uma unidade de medição inercial (**MPU-6050**) no mesmo barramento I²C, em substituição ao sensor LiDAR 360° cogitado apenas na fase conceitual. A locomoção diferencial utiliza dois micromotores DC **N20** (6 V, 300 rpm) com *encoders* magnéticos em quadratura acionados por ponte H dupla **DRV8833** em placa de circuito impresso (PCB) dedicada.
- **Energia e Alimentação ([4.2](../04-projeto-conceitual/energia.md)):** Alimentação primária por bateria **LiPo 2S** (7,4 V nominal, 650 mAh), distribuída por conector XT60 e chave geral para três conversores *step-down* (**MP1584EN**) dedicados (3,3 V para sensores/*encoders*, 5 V para a MCU e 6 V para os motores), isolando os ruídos de comutação da tração e garantindo **34 min 49 s** de autonomia contínua em bancada a 0,90 A (acima dos 30 minutos exigidos pelo RNF04), apoiada por Procedimento Operacional Padrão (POP) de recarga balanceada.
- **Software Embarcado e Plataforma de Telemetria ([4.4](../04-projeto-conceitual/software.md)):** *Firmware* em **C++17** sobre PlatformIO e FreeRTOS estruturado em camadas segundo o ciclo *sense-think-act*, com navegação e envio de telemetria em tarefas concorrentes, *buffer* circular de 600 amostras e troca automática para rede Wi-Fi reserva. O *backend* foi construído sobre **Supabase** (PostgreSQL com RLS e três *Edge Functions*: `corridas`, `telemetria` e `robo`) e o *dashboard* web em **React, Vite e TypeScript**, validados por **1.252 testes automatizados** em Integração Contínua (CI) com cobertura de linhas superior a 80%.

Nos [ensaios de integração e validação](../07-testes/integracao.md) realizados na pista física 4 × 4, o robô concluiu corridas autônomas em dois desenhos distintos de labirinto entre **21,8 s e 31,2 s** (incluindo resolução na primeira tentativa em cerca de 30 s no ensaio de véspera), entregando **98,8% das amostras de telemetria em menos de 2 s** (mediana de 0,09 s) e registrando **8.711 amostras em 56 corridas sem nenhuma perda ou duplicata**. Na **Apresentação Final do Produto (APT, 02/12/2026)**, o robô cumpriu autonomamente o desafio no labirinto oficial **4 × 4** (embora sem comunicação ativa com o *frontend* nessa bateria); no labirinto **12 × 4**, após ir até a metade na primeira tentativa e receber ajustes em campo, completou o percurso até a célula de destino com a ressalva de parar antes do fundo da última célula; por fim, após novo ajuste de última hora na condição de parada, entrou em *loop* na bateria do labirinto **8 × 4**, não concluindo esse último traçado.

| **Indicador Técnico** | **Meta / Requisito** | **Resultado Alcançado** |
|:---|:---|:---|
| Dimensões externas do robô (RNF01) | Máx. 165 × 165 mm | 120 × 108,7 × 81,2 mm (aprovado) |
| Tempo de conclusão no 4 × 4 (RNF03) | Máx. 10 min (600 s) | 21,8 s a 31,2 s nos testes; concluído na APT |
| Desempenho nas pistas maiores na APT (RF01) | Resolver 8 × 4 e 12 × 4 em até 10 min | 12 × 4 percorrido até a última célula (ressalva na parada final); 8 × 4 não concluído (*loop* pós-ajuste) |
| Autonomia energética (RNF04) | 3 corridas consecutivas (30 min) | 34 min 49 s contínuos a 0,90 A em bancada |
| Latência robô → banco (RNF05) | Até 2 s | 98,8% abaixo de 2 s (mediana 0,09 s; P95 0,56 s) |
| Integridade da telemetria (RF16) | Sem perda em quedas de conexão | 0 lacunas e 0 duplicatas em 8.711 amostras (queda real de 39 s validada) |
| Qualidade e verificação de *software* | Cobertura mínima de 80% na CI | 1.252 testes aprovados (847 *firmware*, 145 *backend*, 187 *frontend*, 73 *scripts*) |
| Uso de memória embarcada (`apt-v1`) | Flash < 85% na ESP32 | 36,1% de RAM e 81,7% de Flash |

---

## Discussão de resultados

Esta seção consolida a comparação entre o planejamento inicial e a execução real do projeto, sistematiza os pontos fortes e fragilidades observados e documenta as dificuldades enfrentadas e as lições aprendidas ao longo da disciplina para orientar futuros projetos integradores.

### Planejado x realizado

| **Item** | **Planejado** | **Realizado** |
|:------:|-----------------|---------------|
| **Objetivos** | Desenvolver um Micromouse autônomo capaz de explorar e concluir labirintos desconhecidos nas configurações 4 × 4, 8 × 4 e 12 × 4 em até 10 minutos, sem intervenção humana nem danos à pista, acompanhado de sistema web de telemetria em tempo real e histórico persistido em banco de dados ([TAP](../01-tap.md)). | **Atendido parcialmente.** Nos ensaios de integração, o robô cumpriu integralmente a navegação autônoma, o mapeamento, a telemetria ao vivo e o histórico em dois desenhos do labirinto 4 × 4 (21,8 s a 31,2 s). Na **APT (02/12/2026)**, resolveu o labirinto **4 × 4** (porém sem comunicação com o *frontend* durante a corrida); no **12 × 4**, após ajuste em campo, percorreu o trajeto até o objetivo com ressalva na condição de parada (parando antes do final da última célula); e no **8 × 4**, após novo ajuste na condição de parada, entrou em *loop* e não concluiu. A exibição de consumo de bateria no painel permaneceu desativada (`INA226` desconectado e divisor resistivo pendente de calibração). |
| **Prazos** | Execução entre **07/09/2026** e **04/12/2026**, estruturada nos marcos oficiais da disciplina ([Cronograma](../05-cronograma.md)): **ED1** em `26/10/2026` (testes isolados dos subsistemas), **ED2** em `23/11/2026` (testes de integração) e **APT** em `02/12/2026` (apresentação final do produto). | **Cumprido em todos os marcos oficiais.** As entregas ED1 (`26/10`), ED2 (`23/11`), o teste de integração geral (`24/11`), o congelamento da versão `apt-v1` (`30/11`) e a APT (`02/12`) ocorreram nas datas estipuladas. Internamente, a evolução da arquitetura de *hardware* (Rev 2.0 em `21/10` e Rev 2.1 em `03–10/11`) e o refinamento estrutural em CAD (`05–09/11`) deslocaram a montagem na PCB física para `19/11`, comprimindo a janela de calibração em pista nas duas últimas semanas. |
| **Orçamento** | No [TAP](../01-tap.md): **R$ 780,00** em materiais (**R$ 924,00** com contingência de 15–20%). No [Orçamento Analítico](../06-orcamento.md): **R$ 1.220,51** em materiais e ferramental (**R$ 623,41** de BOM embarcada, **R$ 128,17** de consumíveis e **R$ 468,93** de instrumentação/bancada) + **R$ 95.628,60** em capital intelectual (1.620 h × R$ 59,03/h), totalizando **R$ 96.849,11**. | **Materiais, serviços e componentes (Splitwise da equipe):** **R$ 1.082,62** em 28 despesas lançadas entre `15/10` e `23/11/2026` (~R$ 60,00 por integrante: R$ 402,03 de BOM embarcada, R$ 103,38 de consumíveis, R$ 250,00 de soldagem e R$ 327,21 do labirinto em MDF), ficando **abaixo** do subtotal previsto no orçamento analítico (R$ 1.220,51). **Mão de obra / capital intelectual:** **R$ 95.628,60** (1.620 horas-aluno cumpridas). **Total geral realizado:** **R$ 96.711,22**. O sensor LiDAR inicialmente orçado (R$ 64,59) foi descartado ainda no projeto conceitual e **não chegou a ser comprado**; a infraestrutura de *software* manteve custo **R$ 0,00** (*free tier* do Supabase e GitHub Pages) e o ferramental utilizou laboratórios da FCTE/UnB. Itens já pertencentes a integrantes ou adquiridos fora do rateio (como bateria LiPo 2S, carregador iMAX B6 V3, driver DRV8833, MPU-6050 e impressão 3D) não constam nos lançamentos do Splitwise. |
| **Escopo** | 14 entregas previstas no [TAP](../01-tap.md), cobrindo chassi, tração, sensores, eletrônica, alimentação, *firmware*, algoritmos de percepção/navegação/controle, telemetria, *dashboard* web, banco de dados, pista de testes, integração, validação e documentação técnica. | **Quase integralmente entregue.** Todos os subsistemas físicos e computacionais do robô, a plataforma completa de telemetria e a pista física 4 × 4 foram entregues e documentados (14 de 17 RFs totalmente atendidos e 3 parciais/em verificação; 5 de 9 RNFs totalmente atendidos e 4 parciais/em medição). Ficaram fora da construção física os labirintos **8 × 4** e **12 × 4** (por custo e transporte, embora suportados no *software*), a medição ativa de corrente/consumo de bateria no robô (`INA226` desconectado) e o fechamento formal das medições de tempo de inicialização (RNF08/RNF09) e da parcela banco → tela da latência (RNF05). |

#### Resumo do orçamento (Previsto × Realizado)

A tabela abaixo consolida os custos previstos no [Orçamento Analítico](../06-orcamento.md) em comparação às despesas efetivamente rateadas no Splitwise da equipe (28 lançamentos entre `15/10/2026` e `23/11/2026`, média aproximada de R$ 60,00 por integrante):

| **Categoria** | **Previsto (R$)** | **Realizado (R$)** | **Observações** |
|:---|---:|---:|:---|
| Componentes embarcados do robô (BOM) | 623,41 | 402,03 | ESP32 DevKit V1 (com substituição), motores N20/rodas, 3× MP1584EN, chave, VL53L0X, INA226, passivos, PCB/perfuradas, espaçadores e esferas |
| Consumíveis de montagem | 128,17 | 103,38 | *Jumpers*, tubos termorretráteis, abraçadeiras, pasta térmica e cabos |
| Ferramentas e instrumentação | 468,93 | — | Infraestrutura e bancada providas pelos laboratórios da FCTE/UnB e integrantes |
| Soldagem | — | 250,00 | Lançada em duas despesas (R$ 100,00 e R$ 150,00) |
| Labirinto de testes (MDF, cola, tinta e verniz) | — | 327,21 | Construção física do labirinto 4 × 4 (não constava na estimativa inicial) |
| **Subtotal de materiais e serviços** | **1.220,51** | **1.082,62** | Economia de R$ 137,89 frente ao orçamento analítico de materiais |
| Mão de obra (1.620 horas-aluno) | 95.628,60 | 95.628,60 | Capital intelectual UnB (18 integrantes × 90 h × R$ 59,03/h) |
| **Total Geral** | **96.849,11** | **96.711,22** | Infraestrutura web (*Supabase* e *GitHub Pages*) em *free tier* (R$ 0,00) |

#### Síntese das mudanças arquiteturais (Conceitual × Produto Final)

Ao longo do semestre, o amadurecimento técnico das quatro frentes levou a revisões deliberadas em relação ao projeto conceitual de setembro/2026, resumidas abaixo:

| **Subsistema** | **Concepção Inicial (Set/2026)** | **Produto Final Consolidado (Nov–Dez/2026)** | **Motivação da Mudança** |
|:---|:---|:---|:---|
| **Sensoriamento de paredes** | Sensor LiDAR 360° (`ST-L50B2`) via UART em torre superior | 3× sensores ToF **VL53L0X** (frontal e diagonais) via I²C + `XSHUT` | Redução de massa, altura total do robô e complexidade mecânica/elétrica; descartado antes da compra |
| **Orientação e giro** | Estimativa apenas por *encoders* das rodas | Fusão de *encoders* magnéticos em quadratura + **IMU MPU-6050** | Controle preciso de rumo em giros de 90° e detecção de impacto |
| **Microcontrolador** | ESP32-C3 (DevKitM-1 / Super Mini) | **ESP32 DevKit V1** (ESP32-WROOM) | Maior disponibilidade de GPIOs dedicados para 3× `XSHUT`, I²C, 4 canais de *encoder*, ponte H e ADC |
| **Fonte de energia e regulação** | Bateria Li-ion 2S (18650) + conversores LM2596/MP1584EN + `INA226` + PPTC | Bateria **LiPo 2S** (650 mAh) + 3× **MP1584EN** (3,3 V, 5 V, 6 V) em PCB (`INA226` desconectado) | Menor massa e maior taxa de descarga da LiPo; isolamento de ruído entre motores e lógica; prevenção após queima de pino na ESP32 |
| **Geometria do chassi** | Duas placas com colunas de 25 mm, eixo recuado e 1 esfera de apoio | Dois andares em **PETG** (espaçadores de 55 mm), eixo centralizado e 2 esferas de 3/8" embutidas | Eliminação de colisão de quina em giros (raio reduzido para 72 mm), nivelamento das rodas e espaço seguro para LiPo e PCB |

---

### Análise SWOT

A matriz SWOT a seguir sintetiza a avaliação interna e externa do projeto ao encerramento da disciplina:

| **Forças (*Strengths*)** | **Fraquezas (*Weaknesses*)** |
|:---|:---|
| • Arquitetura completa ponta a ponta funcional (robô autônomo, PCB dedicada, *backend* em nuvem e *dashboard* web).<br>• Excelente desempenho no labirinto 4 × 4 (conclusão em 21,8 s a 31,2 s nos treinos e resolução autônoma na APT).<br>• Suíte robusta com **1.252 testes automatizados** e CI obrigatória (> 80% de cobertura), viabilizando o avanço do *software* antes do robô físico.<br>• Telemetria resiliente com *buffer* de 600 amostras e *failover* de Wi-Fi validado sem perda de pacotes em bancada.<br>• Chassi em PETG de dois andares resistente e dentro das folgas geométricas da célula.<br>• Alta rastreabilidade documental entre requisitos, *issues*, testes e matrizes de risco. | • Construção e validação física restritas ao labirinto **4 × 4**, deixando comportamentos de pistas maiores (8 × 4 e 12 × 4) sem treino físico prévio.<br>• Revisões arquiteturais de sensores e MCU ao longo do semestre comprimiram o tempo disponível para sintonia fina em pista.<br>• Ausência de telemetria no *frontend* durante a bateria válida do 4 × 4 na APT e falta de medição ativa de bateria (`INA226` desconectado / divisor no `GPIO34` pendente).<br>• Sensibilidade residual a travamento em quinas e perda de referência odométrica por patinagem após colisões.<br>• Ajustes de código em campo durante a APT introduziram regressão (*loop* no 8 × 4). |
| **Oportunidades (*Opportunities*)** | **Ameaças (*Threats*)** |
| • Reaproveitamento do robô, do *dashboard* e da documentação aberta como plataforma didática para próximas turmas de PI1.<br>• Evolução para competições universitárias de Micromouse com adição de *flood fill* otimizado e tomada de velocidade (*fast run*).<br>• Expansão modular da pista física em MDF para permitir treinos em geometrias 8 × 4 e 12 × 4. | • Instabilidade ou restrições de redes Wi-Fi locais em ambientes de apresentação/competição.<br>• Queima de componentes eletrônicos sensíveis sem estoque imediato de reposição na bancada.<br>• Concentração de conhecimento específico de integração em poucos integrantes na reta final.<br>• Pressão de tempo entre chamadas de banca induzindo alterações de parâmetros sem bateria completa de regressão. |

---

### Dificuldades enfrentadas no projeto

Ao longo do ciclo de vida do projeto, a equipe enfrentou desafios técnicos, operacionais e de integração que explicam diretamente os resultados observados nos testes e na apresentação final:

1. **Ausência de pistas físicas maiores (8 × 4 e 12 × 4) durante os testes:** Por limitações de custo de material e de transporte, o grupo confeccionou apenas o labirinto físico 4 × 4 (72 × 72 cm). Como toda a calibração experimental de odometria, limiares de abertura lateral e avanço na célula de chegada foi exercitada exclusivamente no 4 × 4, o robô teve ótimo desempenho justamente no formato idêntico ao construído pela equipe, mas enfrentou dificuldades inéditas ao encarar pela primeira vez as pistas oficiais de 12 × 4 e 8 × 4 na APT (como retorno prematuro na metade do percurso inicial do 12 × 4 e parada antes do fundo da última célula).
2. **Efeitos colaterais de ajustes em tempo real (*hotfixes*) durante a APT:** Na tentativa de corrigir rapidamente o comportamento do robô entre as chamadas da banca — primeiro para concluir o 12 × 4 e, em seguida, para ajustar a condição de parada no final da última célula —, as alterações feitas sob pressão e sem possibilidade de rodar ensaios de regressão em pista introduziram um efeito colateral na lógica de decisão/navegação, levando o robô a entrar em *loop* na bateria subsequente do labirinto 8 × 4.
3. **Diferenças entre o ambiente simulado e a física real do labirinto:** Diversos fenômenos só se manifestaram quando o *firmware* foi embarcado no chassi definitivo: os sensores VL53L0X apresentaram *offset* sistemático de 57 mm a 86 mm (exigindo calibração linear individual por sensor); os sensores diagonais atingiam quinas vizinhas e liam aberturas laterais como paredes fechadas (resolvido com filtro de perfil de 4 amostras consecutivas ≥ 190 mm); e colisões em quina com as rodas girando em falso geravam acúmulo indevido de deslocamento nos *encoders*. Além disso, embora validada nos testes prévios, a comunicação com o *frontend* não operou durante a corrida oficial do 4 × 4 na APT.
4. **Mudanças de arquitetura de *hardware* e falhas elétricas de integração:** A transição da concepção inicial (com LiDAR e ESP32-C3) para os três VL53L0X, MPU-6050 e ESP32 DevKit V1 exigiu redesenhar o esquemático elétrico, a distribuição de pinos (incluindo o remanejamento de `IN4` do `GPIO14` para o `GPIO13` na Rev 2.1) e cinco versões de CAD estrutural (corrigindo interferência de giro de 61° na célula e compensando esferas de apoio de 3/8"). Na fase de integração com o robô montado, um pino da ESP32 DevKit V1 queimou e interrompeu a leitura do barramento I²C, exigindo aquisição e troca da placa, desconexão preventiva do sensor `INA226` e adoção da regra estrita de nunca conectar o cabo USB simultaneamente à bateria LiPo.
5. **Sincronismo interdisciplinar em equipe numerosa (18 integrantes em 4 frentes):** Coordenar interfaces mecânicas, elétricas, energéticas e de *software* entre quatro subequipes demandou alinhamentos constantes de dependências (furação de suportes, dimensões de módulos, tensão de barramentos e pinagem), passando ainda por uma transição organizada de gerência geral e de *software* em outubro/2026 e concentrando a integração física completa nas semanas finais após a soldagem da PCB (`19/11`).

---

### Lições aprendidas com a disciplina e o projeto

A execução do projeto em **PI1** proporcionou aprendizados práticos de engenharia de sistemas que extrapolam cada área individual:

1. **Desacoplamento por abstração de *hardware* e Integração Contínua:** A decisão de isolar o *firmware* em camadas (*sense-think-act*) sobre interfaces abstratas e construir um simulador de labirinto (`LabirintoSimulado`) com mais de 1.250 testes automatizados foi decisiva para que o *software* chegasse maduro quando a PCB física ficou pronta em novembro, evitando que atrasos físicos paralisassem a equipe de programação.
2. **Simulação valida lógica, mas não substitui ensaios físicos na escala real do problema:** O contraste nítido entre a consistência do robô no labirinto 4 × 4 (exaustivamente testado em pista própria) e os impasses no 12 × 4 e no 8 × 4 durante a APT comprovou que erros cumulativos de odometria, variações geométricas de pista e condições de contorno de fim de curso precisam ser validados fisicamente em percursos de extensão equivalente aos da avaliação final.
3. **Disciplina de gestão de configuração e *rollback* em demonstrações oficiais:** A regressão sofrida no labirinto 8 × 4 após ajustes feitos entre chamadas na APT ensinou na prática por que sistemas críticos exigem congelamento de código (*feature freeze*), parametrização segura e retorno imediato para uma *release* estável conhecida (como a *tag* `apt-v1`) sempre que um ajuste pontual não puder ser revalidado antes de entrar em pista.
4. **Prototipagem física incremental desde o início do semestre:** Testar sensores reais em bancada e imprimir protótipos rápidos de validação mecânica cedo permite descobrir desvios de leitura, conflitos de pinos de *strapping* e interferências geométricas de giro antes de consolidar a fabricação definitiva do chassi e da PCB.
5. **Segurança elétrica e redundância de componentes críticos:** Trabalhar com baterias LiPo 2S, múltiplos barramentos regulados e microcontroladores alimentados tanto por bancada (USB) quanto por bateria evidenciou a importância de procedimentos operacionais padronizados (POP de recarga, checklist pré-corrida de continuidade e polaridade) e da manutenção de peças de reposição imediata para itens sensíveis.
6. **Comunicação de interfaces em Engenharia de Sistemas:** Em um time multidisciplinar de 18 estudantes, documentar explicitamente contratos entre áreas — tabela única de pinagem (`pinagem.csv` / `Pinos.h`), envelopes dimensionais em CAD, matrizes de risco por frente e dependências cruzadas — mostrou-se tão importante para o funcionamento do robô quanto o desenvolvimento isolado de cada subsistema.

---

### Recomendações para projetos futuros

Com base nas dificuldades superadas e nas lições aprendidas pelo Grupo 01, recomendam-se as seguintes práticas para equipes futuras da disciplina:

1. **Viabilizar testes físicos em corredores longos e configurações maiores desde cedo:** Caso construir e transportar tablados inteiros de 8 × 4 (144 × 72 cm) e 12 × 4 (216 × 72 cm) seja inviável, projetar **módulos encaixáveis de piso e paredes** que permitam montar ao menos corredores retos estendidos e sequências de curvas equivalentes aos labirintos maiores antes da APT.
2. **Validar os sensores principais e o giro físico na primeira quinzena:** Realizar ensaios de bancada dos sensores escolhidos e imprimir um gabarito simples da base com rodas e motores antes de fechar a arquitetura eletrônica e estrutural, evitando redesenhos tardios de chassi e PCB.
3. **Adotar protocolo rígido de *feature freeze* e *rollback* no dia da apresentação:** Levar uma versão estável congelada e gravada como padrão; caso seja indispensável ajustar parâmetros em campo entre baterias, restringir mudanças a constantes isoladas em perfil separado e restaurar imediatamente o binário base se o ajuste afetar estados já validados.
4. **Incluir etapa de *check-up* de conectividade e telemetria no checklist pré-largada:** Antes de autorizar o início oficial na banca, validar no ambiente de rede local do auditório/laboratório o *handshake* completo (`robô` → `Edge Function` → `dashboard`), evitando corridas válidas sem exibição em tempo real no *frontend*.
5. **Prever orçamento para peças de reposição dos componentes críticos:** Incluir desde a primeira compra ao menos uma unidade sobressalente de microcontrolador, driver de ponte H, regulador *buck* e sensor de distância, prevenindo paradas na reta final por queima acidental de pinos.
6. **Planejar a instrumentação dos Requisitos Não Funcionais desde o projeto conceitual:** Definir já na arquitetura como serão aferidos em código os tempos de *boot*/autocalibração e o *timestamp* ponta a ponta até a renderização na tela do navegador.

---

### Questões em aberto

Para continuidade futura do projeto ou evolução do protótipo como plataforma de ensino e competição, permanecem registradas as seguintes pendências técnicas:

1. **Estabilização da navegação em labirintos 8 × 4 e 12 × 4:** Reverter/corrigir a lógica de parada final que ocasionou o *loop* no 8 × 4 durante a APT e refinar o critério de avanço até o centro da última célula em percursos longos com ensaios físicos reais.
2. **Diagnóstico da perda de comunicação com o *frontend* em pista oficial:** Investigar a causa raiz pela qual a corrida do 4 × 4 na APT foi executada pelo robô sem atualização correspondente no *dashboard* web (ex.: roteamento/bloqueio no Wi-Fi local, *timeout* inicial de criação da corrida ou sincronização de sessão no painel).
3. **Aferição de tensão e corrente da bateria no robô (RF14):** Revisar na PCB o divisor resistivo conectado ao `GPIO34` (que apresentava leitura saturada antes de ser ocultada no PR `#575`) e investigar em bancada isolada a hipótese de interferência do módulo `INA226`, permitindo reconectá-lo com segurança para exibir o consumo energético real no *dashboard*.
4. **Mitigação de travamento em quinas e patinagem na odometria (RF12 e RF17):** Aprimorar a geometria frontal/controle de alinhamento lateral nos corredores e detectar patinagem das rodas comparando a variação dos *encoders* com os sensores ToF e a IMU, evitando deriva de posição após colisões repetidas.
5. **Conclusão das medições formais de tempo (RNF05, RNF08 e RNF09):** Instrumentar a medição automatizada do trecho `banco` → `tela` no *dashboard* e consolidar o registro formal em bancada dos tempos de inicialização de *hardware* (≤ 1 s) e de *software* (≤ 2 s).
6. **Reforço mecânico do suporte da chave geral (RNF06):** Redesenhar o alojamento de encaixe da chave liga/desliga na base em PETG, único ponto estrutural que apresentou quebra de encaixe após a bateria de corridas (embora a chave tenha permanecido eletricamente funcional).

---

## Conclusões

O desenvolvimento do **Micromouse Autônomo com Sistema de Telemetria** cumpriu seu papel formativo e integrador na disciplina de **Projeto Integrador de Engenharia 1 (PI1)**, conduzindo a equipe por todas as etapas reais de concepção, projeto detalhado, fabricação, integração, verificação e operação de um produto ciberfísico completo em um único semestre letivo. A substituição fundamentada da concepção inicial com LiDAR por um arranjo compacto com três sensores ToF VL53L0X, IMU MPU-6050, ESP32 DevKit V1, alimentação regulada por bateria LiPo 2S em PCB própria e estrutura de dois andares em PETG resultou em um robô funcional, seguro e aderente às restrições dimensionais e energéticas do tema, sustentado por uma arquitetura de *software* e telemetria com mais de 1.250 testes automatizados.

Os resultados práticos evidenciaram tanto a solidez da engenharia construída quanto aprendizados valiosos sobre os limites entre simulação e operação física em campo. O excelente desempenho no labirinto 4 × 4 — concluído repetidas vezes entre 21,8 s e 31,2 s nos ensaios e resolvido autonomamente na Apresentação Final (APT) — comprovou a eficácia da integração quando validada em pista física real. Em contrapartida, os desafios enfrentados na APT quanto à comunicação com o *frontend* no 4 × 4, ao ajuste de chegada no 12 × 4 e à regressão em *loop* no 8 × 4 demonstraram de forma concreta o impacto de não dispor de pistas físicas maiores para testes prévios e o risco de realizar ajustes de código sob pressão sem bateria de regressão. Ao final do ciclo, o projeto entrega não apenas um protótipo operacional e um *dashboard* completo de supervisão, mas um acervo técnico rastreável e lições maduras de engenharia de sistemas e trabalho multidisciplinar para toda a equipe e futuras turmas da FCTE/UnB.

---

## Histórico de versões

| **Versão** | **Data** | **Descrição** | **Autor(es)** | **Revisor(es)** |
|:----------:|:--------:|---------------|---------------|-----------------|
| 0.1 | 02/09/2026 | Criação do documento a partir do template da disciplina | Cláudio Henrique | — |
| 1.0 | 03/12/2026 | Preenchimento completo do relatório de encerramento: resumo executivo, planejado × realizado, análise SWOT, dificuldades, lições aprendidas, recomendações, questões em aberto e conclusões pós-APT | Elias Faria de Oliveira | Grupo 01 |
| 1.1 | 04/12/2026 | Incorporação dos valores realizados do Splitwise (R$ 1.082,62 em materiais/serviços e R$ 96.711,22 no total) com tabela resumo e correção dos links relativos após reorganização em subpasta | Elias Faria de Oliveira | — |
