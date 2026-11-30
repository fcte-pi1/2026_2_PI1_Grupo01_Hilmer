# Firmware

Firmware do micromouse para o ESP32 DevKit V1 (Arduino Core, C++17), organizado nas camadas *sense-think-act* definidas na [arquitetura de software](../../docs/04-projeto-conceitual/software.md). O projeto usa [PlatformIO](https://platformio.org/).

A documentação detalhada do código (camadas, tipos, pinagem, interface dos sensores de distância, tarefas e testes) está em [Firmware: implementação](../../docs/04-projeto-conceitual/firmware.md). Os arquivos `.h` têm comentários de documentação no formato Doxygen (`///`).

## Versão da apresentação final (`apt-v1`)

A tag **`apt-v1`** marca o firmware usado na apresentação final (APT). Ela aponta para o commit `38cd9fb` da `main`, que tem o envio do mapa ao banco (#574) e a bateria "sem medida" no lugar de leituras impossíveis (#575).

Regressão dessa versão, em 30/11/2026: 847 testes nativos, os 6 ambientes da placa compilando, 73 testes dos scripts de bancada, 145 do backend e 187 do frontend. O firmware do robô usa 36,1% da RAM e 81,7% da Flash.

Para gravar essa versão no robô:

> **Atenção:** nunca ligue o cabo USB com a bateria ligada. A USB e o VIN da DevKit juntos, sem isolamento, podem queimar a ESP32 (risco 2 da matriz de riscos da eletrônica). Para gravar pelo cabo, **desligue a chave geral** antes de conectar o USB. Com a bateria ligada, grave só pelo Wi-Fi.

```bash
git fetch --tags
git checkout apt-v1
cd src/firmware
# Pelo cabo USB, com a chave geral DESLIGADA (largada em qualquer célula, o padrão):
pio run -e esp32_devkit -t upload
# Pelo Wi-Fi, só com a bateria e o robô na mesma rede, largada fixa na célula oficial (a usada nas corridas da ED2):
pio run -e esp32_devkit_largada_fixa_ota -t upload --upload-port <IP do robô ou micromouse.local>
```

Depois de gravar, volte para a `main` com `git checkout main`. Não grave outra versão na véspera da APT sem repetir a regressão.

## Estrutura

```
src/firmware/
├── platformio.ini     # ambientes esp32_devkit (robô), native (testes no computador), native_cobertura (testes com cobertura, usado no CI), bancada_geral_devkit, bancada_tof_devkit e bancada_deslocamento_devkit (firmwares de bancada)
├── src/main.cpp       # ponto de entrada: cria as tarefas FreeRTOS (navegação e telemetria)
├── src/bancada/       # programas de bancada, fora do firmware do robô
├── lib/               # uma biblioteca por camada
├── scripts/           # ferramentas de bancada no computador (Python)
└── test/              # testes unitários e de integração (Unity)
```

| Pasta em `lib/` | Camada | O que entra |
|---|---|---|
| `nucleo` | Base | Tipos compartilhados (`Direcao`, `Lado`, `EstadoParede`, `PosicaoCelula`, `Pose`, `DistanciasLaterais`), constantes e pinagem |
| `hal` | Interfaces de hardware | Interfaces abstratas (`ISensorDistancia`, `IEncoder`, `IMotores`, `IBarramentoI2c` e `IImu`) |
| `percepcao` | Percepção | Classificação `parede`/`livre` para os 3 sensores ToF (VL53L0X) com limiares por lado, filtro digital e saturação defensiva (#379) |
| `calibracao` | Calibração | Desvio de cada VL53L0X contra distância conhecida (`CalibradorTof`), calibração do giroscópio (`CalibradorGiro`) e rotina unificada de calibração dentro de 1 s (#240, HU-13 / RF-13 / RNF-08) |
| `inicializacao` | Boot | Autoteste do boot (`AutotesteBoot`): varredura do I²C, conferência dos 4 dispositivos e relatório (`RelatorioBoot`), com os parâmetros em `ConfiguracaoBoot.h` |
| `falhas` | Robustez | Falha do I²C durante a corrida (#241): tentativas, reinício e recuperação dos 4 dispositivos (`SupervisorI2c`), leitura de cada ToF pelas amostras (`VigiaTof`) e motores parados enquanto durar a falha (`TravaFalhaI2c`), com os parâmetros em `ConfiguracaoFalhasI2c.h` |
| `tof` | Sensoriamento | Regra de validade das leituras dos 3 VL53L0X (`CombinadorTof`) e seus parâmetros provisórios (`ConfiguracaoTof.h`), sem Arduino |
| `imu` | Sensoriamento | Giroscópio: conversão da leitura do MPU6050, calibração do viés, ângulo de giro (`IntegradorGiro`) e o ciclo da tarefa da IMU (`AcompanhadorGiro`) |
| `deslocamento` | Sensoriamento | Deslocamento sem encoder: estimativa pela potência dos motores (`EncoderEstimado`, `MotoresComEstimativa`) e correção pelos ToF; todos os ajustes em `ConfiguracaoDeslocamento.h` |
| `encoders` | Sensoriamento | Decodificação em quadratura (x4) dos canais A e B, conversão de pulsos em milímetros (calibrável) e distância percorrida por cada roda |
| `mapeamento` | Mapeamento | Mapa do labirinto (4 paredes por célula) e armazenamento em memória |
| `navegacao` | Navegação | Localização (`Odometria`: pose pela odometria diferencial dos encoders), decisão de movimento (`Navegacao`), detecção do objetivo (`DetectorObjetivo`) e as fases do robô na telemetria (`FaseCorrida`, #242) |
| `atuacao` | Atuação | Controle dos motores, correção de trajetória e rumo pelo giroscópio, giros de 90° e 180° em malha fechada (`ControleGiro`) e trava dos motores (`MotoresComTrava`) (#190, #191) |
| `comunicacao` | Comunicação | Pacotes de telemetria (`TelemetriaJson`), serialização JSON do mapa (`MapaJson`) e *buffer* de reenvio |
| `simulacao` | Falsos para teste | `SensorDistanciaSimulado`, um `ISensorDistancia` que devolve as leituras configuradas pelo teste, `LabirintoSimulado`, o labirinto de referência que alimenta o `SensorDistanciaSimulado`, `TofSimulado`, os 3 VL53L0X no labirinto, com amostras brutas pelo `CombinadorTof` real, `EncoderSimulado`, um `IEncoder` com a contagem definida pelo teste, `MotoresSimulados`, um `IMotores` que guarda o último comando, `BarramentoI2cSimulado`, um `IBarramentoI2c` com os dispositivos escolhidos pelo teste, e `ImuSimulado`, um `IImu` com taxa, viés, ruído e falha definidos pelo teste, sem hardware |
| `drivers_esp32` | Implementações do hardware | Drivers que dependem do Arduino (3 VL53L0X e varredura pelo I²C, MPU6050, barramento I²C com mutex, encoders, DRV8833, WiFi) |

## Regras de dependência

- As camadas de lógica (`nucleo`, `percepcao`, `calibracao`, `mapeamento`, `navegacao`, `comunicacao`, `simulacao`) **não incluem `Arduino.h`**. Assim elas compilam e são testadas no computador, sem a placa.
- O acesso ao hardware passa pelas interfaces de `hal`. Os drivers reais ficam em `drivers_esp32`, e `src/main.cpp` liga cada driver à sua interface.
- Para testar a lógica sem sensor, use o `SensorDistanciaSimulado` (`lib/simulacao`): `definirLeituraFixa` repete uma leitura, `enfileirarLeitura` entrega leituras em sequência, `simularFalha(true)` faz o sensor parar de responder e, com um `LabirintoSimulado`, `posicionar` faz a leitura vir da posição do robô (veja [Labirinto simulado](#labirinto-simulado)).
- Evite alocação dinâmica na lógica: o maior labirinto tem 12×4 células, então estruturas de tamanho fixo (`MAX_LINHAS_LABIRINTO` × `MAX_COLUNAS_LABIRINTO`) bastam. O `Mapa` e o Flood Fill reservam o mapa de exploração da largada em qualquer célula, 7 × 23 (`MAX_LINHAS_EXPLORACAO` × `MAX_COLUNAS_EXPLORACAO`).

## Mapa do labirinto

O `Mapa` (`lib/mapeamento`) guarda o estado das quatro paredes de cada célula. O tamanho vem do enum `DimensaoMapa` (`Labirinto4x4`, `Labirinto8x4` e `Labirinto12x4`), escrito como colunas × linhas: `Labirinto12x4` tem 12 colunas e 4 linhas. A matriz tem capacidade fixa para o maior labirinto, sem alocação dinâmica, e o objeto ocupa 195 bytes.

**Eixos:** a partida é a célula (0, 0), no canto inferior esquerdo; Norte aumenta a linha e Leste aumenta a coluna. `vizinha()` (`nucleo/Direcao.h`) calcula a célula ao lado de uma posição.

```cpp
Mapa mapa(DimensaoMapa::Labirinto12x4);
mapa.registrarParede({0, 0}, Direcao::Norte, EstadoParede::Parede);
mapa.obterParede({1, 0}, Direcao::Sul);  // Parede: a célula vizinha foi atualizada junto
```

| Regra | Comportamento |
|---|---|
| Paredes ainda não observadas | `Desconhecido` |
| Perímetro | Já nasce como `Parede` |
| Registro | Grava também o lado oposto da célula vizinha |
| Estado já conhecido | `registrarParede` não sobrescreve: retorna `JaConhecida` (mesmo valor) ou `Conflito` (valor diferente); a política para o conflito fica com quem chama |
| Entrada inválida | `Invalida`: célula fora do mapa ou estado `Desconhecido` |
| Comparação | `==` compara o tamanho e todas as paredes |

### Armazenamento do mapa

O `ArmazenamentoMapa` (`lib/mapeamento`) é o dono do único `Mapa` da corrida. Ele fica em `src/main.cpp`, como variável estática fora das tarefas, para que reiniciar o estado de navegação (por exemplo, após uma colisão) ou perder a conexão não apague o mapa (HU-04).

```cpp
armazenamentoMapa.iniciarCorrida(DimensaoMapa::Labirinto12x4);  // único jeito de zerar o mapa
Mapa& paraNavegacao = armazenamentoMapa.mapa();                  // lê e registra paredes
const Mapa& paraTelemetria = armazenamentoMapa.mapa();           // só lê (pelo acesso const)
```

O armazenamento não pode ser copiado, e o acesso `const` impede que a telemetria altere o mapa; as duas regras são conferidas em tempo de compilação. Medido na placa, o objeto ocupa **196 bytes** de RAM estática (`.bss`): 195 do mapa e 1 do indicador de corrida.

## Labirinto simulado

O `LabirintoSimulado` (`lib/simulacao`) é um labirinto com todas as paredes conhecidas. Com ele, o `SensorDistanciaSimulado` devolve o que o sensor real veria na posição do robô, sem digitar leituras à mão. Serve para testar a classificação de paredes e a atualização do mapa num labirinto inteiro.

**Formato do texto.** O labirinto é escrito em ASCII: cada célula ocupa 4 colunas e 2 linhas de texto, `+` marca os cantos, `---` uma parede horizontal, `|` uma parede vertical e espaço é passagem livre. A primeira linha é a borda Norte e a partida (0, 0) é a célula do canto inferior esquerdo, como no `Mapa`. Cada parede aparece uma única vez, então as duas células vizinhas sempre concordam. Há um exemplo de cada tamanho (4×4, 8×4 e 12×4) em `test/test_labirinto_simulado/LabirintosExemplo.h`.

```cpp
LabirintoSimulado labirinto;
labirinto.carregar(exemplos::LABIRINTO_4X4);   // ResultadoCarga::Carregado
labirinto.temParede({0, 0}, Direcao::Leste);   // true

SensorDistanciaSimulado sensorSimulado;
sensorSimulado.usarLabirinto(labirinto);                // o labirinto precisa continuar vivo
sensorSimulado.posicionar({{0, 0}, Direcao::Norte});
DistanciasLaterais d;
sensorSimulado.lerDistanciasLaterais(d);                // d = {630, 90, 90} (frente, esquerda, direita, em mm)
```

**Distâncias.** O robô fica no centro da célula: a parede da própria célula está a 90 mm e cada célula livre no caminho soma 180 mm. Com o robô virado para Norte em (0, 0) do 4×4 há três células livres à frente, ou seja, 90 + 3 × 180 = 630 mm.

| Operação | O que faz |
|---|---|
| `carregar(texto)` | Lê o labirinto. Se o texto for inválido, devolve o motivo (`TamanhoInvalido`, `CaractereInvalido`, `ParedeIncompleta` ou `PerimetroAberto`) e mantém o labirinto anterior |
| `temParede(celula, direcao)` | `true` se há parede naquele lado; célula fora do labirinto conta como parede |
| `distancias(pose, saida)` | Distâncias à frente, à esquerda e à direita para a pose; `false` sem carga ou com a célula fora do labirinto |
| `SensorDistanciaSimulado::usarLabirinto` e `posicionar` | Liga o modo labirinto. A falha e a fila continuam com prioridade; sem `posicionar`, vale a leitura fixa; com a pose fora do labirinto, a leitura falha |

## Calibração dos Sensores e Giroscópio (`lib/calibracao`)

A camada `lib/calibracao` implementa a autocalibração dos sensores de distância VL53L0X e do giroscópio MPU6050 com o robô parado na célula de partida ([#240](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/240), HU-13 / RF-13 / RNF-08).

A rotina unificada atende a todos os critérios de pronto da issue:
1. **Viés do giroscópio:** calculado pela média aritmética de amostras com o robô parado; a rotina é recusada/abortada se o robô se mover durante a calibração (`CalibradorGiro`).
2. **Desvio dos ToF:** calculado e guardado por sensor (frente, esquerda e direita) contra referências conhecidas, aplicado diretamente nas leituras com saturação (`CalibradorTof`).
3. **Orçamento de 1 segundo (RNF-08):** duração medida e controlada pela `RotinaCalibracao`; caso a calibração ultrapasse 1000 ms, o estado é marcado como `TempoExcedido`.
4. **Testes no computador:** testável sem hardware usando `ImuSimulado` e `SensorDistanciaSimulado`/`TofSimulado`.

**Tudo ou nada.** A rotina só entrega resultado em `Sucesso`. Em qualquer outro estado, `desviosTof()` e `viesGiroDecimosDps()` devolvem zero e `corrigirTof()`/`corrigirGiro()` devolvem a leitura como veio: um ToF calibrado enquanto o giroscópio acusava movimento não é confiável.

### Na placa (`main.cpp`)

1. No `setup()`, depois do autoteste aprovado e da IMU iniciada, `calibrarSensores()` roda a `RotinaCalibracao` a cada 10 ms até ela terminar (no máximo 1 s) e escreve `{"status":"calibracao","estado":"sucesso","duracao_ms":...,"no_prazo":true}` no log. O robô precisa estar parado na célula de partida.
2. **Giroscópio:** com `Sucesso`, o viés vai para o `AcompanhadorGiro` (`definirVies`) e o ângulo já vale. Sem `Sucesso`, a tarefa da IMU calibra o viés sozinha nos primeiros 2 s (`AMOSTRAS_CALIBRACAO_GIRO` de `ConfiguracaoImu.h`), como antes.
3. **ToF:** a tarefa de navegação aplica `corrigirTof()` a toda leitura válida; a telemetria e o deslocamento já recebem a leitura corrigida.
4. **Referências da largada** (`REFERENCIAS_TOF_NA_LARGADA`): paredes dos dois lados a 54 mm da face do sensor e **frente sem referência** (`SEM_REFERENCIA_TOF_MM`), porque a frente da célula de partida é o caminho do labirinto. Um lado sem referência fica fora da calibração (desvio zero, variação ignorada). Para calibrar o ToF frontal, ponha uma parede a uma distância conhecida e use `iniciar(referencias)`.
5. **Desvio máximo** (`DESVIO_MAXIMO_TOF_MM`, 30 mm): um desvio maior é quase sempre referência errada (o robô não estava onde se esperava). A calibração é descartada (`DesvioForaDaFaixa`) e as leituras seguem sem correção.

```cpp
RotinaCalibracao rotina;  // ConfiguracaoRotinaCalibracao padrão
rotina.iniciar();

// Execução passo a passo ou via método executar:
EstadoRotinaCalibracao resultado = rotina.executar(sensorDistancia, imu);
if (resultado == EstadoRotinaCalibracao::Sucesso) {
  DistanciasLaterais distCorrigida = rotina.corrigirTof(distBruta);
  int16_t taxaCorrigida = rotina.corrigirGiro(taxaBruta);
  uint32_t duracaoMs = rotina.duracaoMedidaMs(); // <= 1000 ms (RNF-08)
}
```

| Componente | Responsabilidade | Comportamento em caso de movimento |
|---|---|---|
| `CalibradorTof` | Desvio por lado: `média arredondada − referência` (mm) | Se `maior − menor > variacaoMaximaMm`, estado `Recusada` e mantém desvios anteriores; desvio acima de `desvioMaximoMm`, `ForaDaFaixa` |
| `CalibradorGiro` | Viés do giroscópio Z: `média arredondada das amostras` (décimos de °/s) | Se `maior − menor > variacaoMaximaDecimosDps`, estado `Recusada` e mantém viés anterior |
| `RotinaCalibracao` | Orquestração simultânea dos sensores e controle da duração | Estado `RecusadaPorMovimento` se qualquer sensor acusar movimento; `TempoExcedido` se passar de 1 s; `DesvioForaDaFaixa` se a referência dos ToF estiver errada |

### Valores nominais e provisórios (`ConfiguracaoCalibracao.h`)

| Parâmetro | Constante | Valor | Nota |
|---|---|---|---|
| Orçamento total | `ORCAMENTO_CALIBRACAO_MS` | **1000 ms** | RNF-08; duração medida e verificada na rotina |
| Fatia prevista ToF | `ORCAMENTO_CALIBRACAO_TOF_MS` | **400 ms** | 10 amostras × ~33 ms ≈ 330 ms |
| Fatia prevista Giro | `ORCAMENTO_CALIBRACAO_GIRO_MS` | **500 ms** | 50 amostras × 10 ms = 500 ms |
| Amostras ToF | `AMOSTRAS_CALIBRACAO_TOF` | **10** | Período de ~33 ms do VL53L0X |
| Amostras Giro | `AMOSTRAS_CALIBRACAO_BOOT_GIRO` | **50** | Período de 10 ms da IMU |
| Variação máx. ToF | `VARIACAO_MAXIMA_CALIBRACAO_TOF_MM` | **8 mm** | Acima disso assume oscilação ou robô mexendo |
| Variação máx. Giro | `VARIACAO_MAXIMA_CALIBRACAO_GIRO_DECIMOS_DPS` | **50** (5 °/s) | Acima disso assume robô em movimento |
| Distância referência | `DISTANCIA_REFERENCIA_TOF_MM` | **54 mm** | Geometria nominal da célula com sensores recuados |
| Desvio máximo ToF | `DESVIO_MAXIMO_TOF_MM` | **30 mm** | Acima disso a referência provavelmente está errada |

Testes:
- `pio test -e native -f test_calibracao_tof` (testes unitários dos ToF)
- `pio test -e native -f test_rotina_calibracao` (testes do giroscópio, orquestração e RNF-08 com `ImuSimulado`)
- `pio test -e native -f test_integracao_calibracao` (integração: ToF desviado → calibração → mapa do 4×4 idêntico ao labirinto; viés do giroscópio → ângulo parado em zero e giro de 90°)

## Percepção ToF (VL53L0X) e classificação de paredes

A camada de percepção (`lib/percepcao`, `ClassificadorParede`) processa as leituras de distância dos 3 sensores Time-of-Flight VL53L0X (frontal, esquerdo e direito, I²C) introduzidos na Rev 2.0 em substituição ao LiDAR ([#379](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/379), HU-02).

```cpp
ClassificadorParede classificador; // Inicializa com ConfiguracaoPercepcao padrão
DistanciasLaterais leitura = {54, 250, 52}; // Leitura dos ToF em mm
ClassificadorParede::ResultadoClassificacao paredes = classificador.classificar(leitura);
// paredes.frente: Parede, paredes.esquerda: Livre, paredes.direita: Parede
```

### Geometria dos sensores e dedução dos limiares

No labirinto da competição, a célula mede 180 mm (`TAMANHO_CELULA_MM`) e as paredes têm 12 mm de espessura (`ESPESSURA_PAREDE_MM`), resultando em um corredor livre de 168 mm. Com o robô centralizado, a distância do centro do robô à parede é de **84 mm** (`DISTANCIA_CENTRO_A_PAREDE_MM`).

O chassi possui 120 mm de largura (meia largura: 60 mm) e 100 mm de comprimento (meio comprimento: 50 mm). Se os sensores laterais fossem montados na borda externa do chassi, a distância até a parede seria de apenas $84 - 60 = 24\text{ mm}$, valor que cai abaixo do limite operacional confiável do VL53L0X (~30 mm). Portanto, a montagem física exige sensores recuados em relação à borda.

Para um sensor com offset $d_{\text{offset}}$ em relação ao centro do robô na direção da medição:
- **Distância nominal com parede imediata:** $d_{\text{parede}} = 84 - d_{\text{offset}}$
- **Distância nominal com passagem livre (parede na célula seguinte):** $d_{\text{livre}} = d_{\text{parede}} + 180\text{ mm}$
- **Limiar de decisão ideal (ponto médio):** $\text{limiar} = d_{\text{parede}} + 90\text{ mm}$

Adotando provisoriamente um offset de montagem de $30\text{ mm}$ (sensores recuados 30 mm para o interior do chassi):
- $d_{\text{parede}} = 84 - 30 = 54\text{ mm}$ (com boa margem acima dos 30 mm mínimos do VL53L0X).
- $d_{\text{livre}} = 54 + 180 = 234\text{ mm}$ (ou fora de alcance em corredores abertos).
- $\text{Limiar ideal} = 54 + 90 = 144\text{ mm}$, adotado provisoriamente como **140 mm**.

O valor de 140 mm também é 100% compatível com o ambiente simulado (`LabirintoSimulado`), onde paredes imediatas medem 90 mm ($\le 140\text{ mm} \to \text{Parede}$) e passagens livres medem $\ge 270\text{ mm}$ ($> 140\text{ mm} \to \text{Livre}$).

### Valores provisórios de configuração (`ConfiguracaoPercepcao.h`)

| Parâmetro | Constante | Valor provisório | Origem / Justificativa |
|---|---|---|---|
| Limiar frontal | `limiarFrenteMm` | **140 mm** | Ponto de decisão para offset frontal de 30 mm (centro da célula: 54 mm vs 234 mm) |
| Limiar esquerdo | `limiarEsquerdaMm` | **140 mm** | Ponto de decisão para offset lateral de 30 mm (robô centralizado: 54 mm vs 234 mm) |
| Limiar direito | `limiarDireitaMm` | **140 mm** | Ponto de decisão para offset lateral de 30 mm (robô centralizado: 54 mm vs 234 mm) |
| Distância mínima | `distanciaMinimaMm` | **30 mm** | Limite operacional inferior do VL53L0X (datasheet ST DocID029104) |
| Distância máxima | `distanciaMaximaMm` | **1200 mm** | Alcance máximo confiável em ambiente interno sem alvos difusos de alta refletância |
| Código fora de alcance | `DISTANCIA_OUT_OF_RANGE_TOF_MM` | **8190 mm** | Código retornado pelo firmware/hardware VL53L0X na ausência de eco de retorno |
| Tipo de filtro | `tipoFiltro` | **`Mediana`** | Mediana sobre janela de até 16 amostras, imune a outliers pontuais |

> [!WARNING]
> **Valores provisórios:** os limiares e offsets acima foram calculados teoricamente a partir das dimensões do labirinto e do esquemático Rev 2.0. A calibração final e o ajuste dos offsets dependem da medição na bancada com o hardware real montado ([#175](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/175)).

### Tratamento defensivo de limites e filtro de ruído

- **"Fora de alcance" ($\ge 8190\text{ mm}$ ou $> 1200\text{ mm}$):** interpretado como lado livre. A função `tratarDistancia()` satura a medida em 1200 mm, garantindo que o valor fique estritamente acima do limiar ($\to \text{Livre}$).
- **"Abaixo do mínimo" ($< 30\text{ mm}$):** interpretado como parede muito próxima (ou robô encostado na parede). A função satura a medida em 30 mm, garantindo que o valor fique estritamente abaixo do limiar ($\to \text{Parede}$).
- **Filtro digital:** o método `classificar(amostras, quantidade)` filtra um lote de amostras antes da decisão. O filtro padrão por **mediana** descarta outliers pontuais (como um falso fora de alcance de 8190 mm durante a passagem por uma parede ou uma queda espúria momentânea para 0 mm num corredor aberto), mantendo a integridade do mapa.

## Controle de movimento

O `ControleMovimento` e o `ControleGiro` (`lib/atuacao`) controlam a trajetória e orientação do robô no labirinto: avanço retilíneo centralizado no corredor com parada frontal ([#191](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/191), HU-12), correção contínua do desvio de rumo pelo giroscópio e giros de 90° e 180° no próprio eixo em malha fechada ([#190](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/190), HU-11).

```cpp
// Avanço com centralização lateral e correção de rumo pelo giroscópio:
ControleMovimento controle;
controle.definirRumoAlvo(0); // Rumo reto na partida (0 m°)
EstadoMovimento estado = controle.atualizar(sensor, motores, 100, leituraGiro);
if (estado == EstadoMovimento::ParadoNaParede) {
  // Giro de 90° para a direita em malha fechada:
  ControleGiro giro;
  giro.iniciarGiro90Direita(leituraGiro.anguloMiligraus);
  while (!giro.concluido()) {
    giro.atualizar(leituraGiro, motores, 10);
  }
  controle.reiniciar(giro.anguloAlvoMiligraus()); // Novo rumo alvo travado
}
```

| Regra | Comportamento |
|---|---|
| Centralização lateral | PD sobre o deslocamento lateral: `(esquerda - direita) / 2` com parede dos dois lados, ou a diferença para 84 mm com uma só; sem parede ao lado, segue reto |
| Correção de rumo | PD sobre o erro angular de guinada: $e = \text{rumoAlvo} - \text{anguloAtual}$. Em trechos abertos (`SemReferencia`), o giroscópio é a referência que mantém a linha reta; em corredores com paredes, atua como amortecimento |
| Correção total | Soma da centralização lateral com a correção de rumo, limitada a `correcaoMaximaPercentualDaBase` (60%) da potência base, impedindo que qualquer roda inverta durante cruzeiro |
| Parada frontal | Cruzeiro (400) até 264 mm da parede, rampa até a mínima (150) e parada a 84 mm, o centro da célula |
| Giros de 90° e 180° | Rotação diferencial no lugar em malha fechada sobre o ângulo integrado (`ControleGiro`): rampa proporcional com desaceleração suave até a potência mínima (150), parada com freio ao atingir a tolerância configurável (padrão $\pm 2,0^\circ$) e confirmação por ciclos de estabilização |
| Deslizamento do piso | Sem encoders nas rodas na Rev 2.0, a malha fechada no ângulo do giroscópio compensa escorregamento dos pneus e desníveis do solo (HU-11), mantendo giros precisos e avanço retilíneo |
| Parado / Falha | `ParadoNaParede` e `ParadoSemLeitura` freiam até `reiniciar()`; timeout de giro acusa `Timeout` e freia |

### Parâmetros provisórios de giro e rumo (`ConfiguracaoGiro.h` e `ConfiguracaoControle.h`)

| Parâmetro | Constante / Campo | Valor provisório | Origem / Justificativa |
|---|---|---|---|
| Tolerância do giro | `toleranciaMiligraus` | **2 000 m° (2,0°)** | Erro angular admissível para o robô sair alinhado na célula seguinte |
| Potência máxima de giro | `potenciaMaxima` | **350** | Limita a aceleração angular para evitar derrapagem violenta |
| Potência mínima de giro | `potenciaMinima` | **150** | Vence a zona morta de atrito estático dos micromotores N20 |
| Ganho proporcional do giro | `ganhoProporcionalDecimos` | **40 (4,0 pot/°)** | Desacelera a rotação conforme o robô se aproxima do alvo angular |
| Timeout do giro | `tempoMaximoGiroMs` | **2 500 ms** | Fail-safe caso o robô colida ou fique preso durante a rotação |
| Ciclos de estabilização | `ciclosEstabilizacao` | **3 ciclos (30 ms)** | Impede falsos positivos causados por simples cruzamento rápido da meta |
| Ganho proporcional de rumo | `ganhoRumoProporcionalDecimos` | **80 (8,0 pot/°)** | Corrige desvios angulares durante o avanço retilíneo |
| Ganho derivativo de rumo | `ganhoRumoDerivativoDecimos` | **20 (2,0 pot/(°/s))** | Amortece a taxa de rotação para evitar serpentear no corredor |
| Correção máxima de rumo | `correcaoRumoMaxima` | **200** | Limita a autoridade de correção angular sobre os motores |

O `MotoresDrv8833` (`lib/drivers_esp32`) aplica a potência com PWM de 20 kHz e 10 bits nos GPIO 4 a 7, no modo *fast decay*; `parar()` liga IN1 e IN2 (freio). O motor direito fica invertido no `main.cpp`, pela montagem espelhada.

## Motores N20 (DRV8833)

Os dois motores N20 são acionados pelo DRV8833 com PWM nas quatro entradas (`MotoresDrv8833`, em `drivers_esp32`). Os pinos vêm de `Pinos.h`: IN1/IN2 = GPIO25/GPIO26 (motor esquerdo) e IN3/IN4 = GPIO27/GPIO14 (motor direito, invertido no `main.cpp` pela montagem espelhada).

| Peça | Onde | O que faz |
|---|---|---|
| `ConfiguracaoMotores.h` | `lib/atuacao` | Frequência e resolução do PWM e o **duty máximo** em movimento |
| `SinaisDrv8833.h` | `lib/atuacao` | Potência de uma roda → duty de IN1 e IN2 (frente, ré, roda livre e freio) |
| `MotoresDrv8833` | `lib/drivers_esp32` | Freia antes de ligar o PWM e escreve os duties nos pinos |
| `ProtecaoMotorTravado` | `lib/atuacao` | Diz se o robô está travado sem usar encoder: potência alta por 500 ms sem variação do ToF frontal **e** do giroscópio |
| `MotoresComProtecao` | `lib/atuacao` | Decorador de `IMotores`: repassa os comandos, roda a proteção a cada ciclo e, travado, freia e recusa comandos até `liberar()` |

**Duty máximo.** A potência máxima pedida pelo controle (`POTENCIA_MAXIMA`, 1000) vira `DUTY_MAXIMO_MOTORES`, e não 100%: as potências menores ficam proporcionais. O freio sempre usa o duty total. O teste `test_motores` confere que nenhuma potência passa do limite.

**No `main.cpp`.** As camadas dos motores ficam nesta ordem, de fora para dentro: `MotoresComTrava` (#50) → `MotoresComProtecao` (#341) → `MotoresComEstimativa` (#380) → `MotoresDrv8833`. O resto do firmware comanda `motoresTracao`, a camada de fora, nunca `motores` direto. A navegação chama `motoresProtegidos.atualizarProtecao(medidasDaProtecao(leituraTof), 10)` a cada ciclo, com o ToF frontal (#344) e a taxa do giroscópio sem o viés (#378). **O giroscópio é obrigatório**: sem ele, um giro no lugar (ToF frontal parado) seria lido como motor travado. Por isso, sem ToF ou sem giroscópio válidos (por exemplo, antes da calibração do viés), a medida vai como inválida: a proteção não freia por engano, mas também não protege. Quando ela corta, a navegação escreve `{"status":"motor_travado"}` no log.

### Tranco no boot

No reset do ESP32, antes de o firmware rodar, o GPIO14 (IN4 do motor direito) emite um pulso PWM curto da ROM. **O motor direito pode dar um tranco** nos primeiros instantes depois de ligar ou de um reset (até o `setup()`).

O que o firmware faz: `motores.iniciar()` é a **primeira linha** do `setup()`. Ele põe os quatro pinos como saída em nível alto (freio) e só depois liga o PWM, já com duty total (freio também).

O que o firmware **não** consegue evitar é o intervalo antes do `setup()`. Opções, a decidir com a eletrônica:

- **Na bancada:** ligar e resetar o robô com as rodas fora do chão.
- **No hardware:** um resistor de pull-down no IN4, para o pino ficar em nível baixo (roda livre) enquanto a ROM não o controla, ou o nSLEEP do DRV8833 num GPIO livre do DevKit.

### Valores provisórios

A eletrônica ainda não informou a tensão do VM (bateria 2S ou 5 V) nem a tensão nominal, a redução e a corrente de travamento do N20. Ajuste na bancada:

| Parâmetro | Arquivo | Valor | Como conferir |
|---|---|---|---|
| Frequência do PWM | `ConfiguracaoMotores.h` | 20 kHz | O motor não chia nem esquenta parado em duty baixo |
| Resolução do PWM | `ConfiguracaoMotores.h` | 10 bits (0 a 1023) | — |
| Duty máximo em movimento | `ConfiguracaoMotores.h` (`LIMITE_DUTY_MOTORES_MILESIMOS`) | 70% | N20 de 6 V na bateria 2S carregada (6 / 8,4 ≈ 71%). Com VM de 5 V, pode subir para 100% |
| Motor direito invertido | `main.cpp` | sim | `definirPotencia({300, 300})` faz as duas rodas andarem para a frente |
| Potência que conta como duty alto | `ConfiguracaoProtecaoMotor.h` | 300 (30%) | Acima da zona morta do N20 |
| Tempo até considerar travado | `ConfiguracaoProtecaoMotor.h` | 500 ms | Prender uma roda com a mão em potência de cruzeiro: o corte vem antes de o driver esquentar |
| Variação mínima do ToF frontal | `ConfiguracaoProtecaoMotor.h` | 5 mm | Acima do ruído do VL53L0X |
| Taxa de giro mínima | `ConfiguracaoProtecaoMotor.h` | 5 °/s | Acima do ruído do giroscópio parado |

## Deslocamento sem encoder

Na Rev 2.0 os encoders ainda não estão instalados. Enquanto isso, o deslocamento é **estimado pela potência comandada vezes o tempo** e **corrigido pelos ToF** ([#380](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/380)). O `EncoderEstimado` implementa o `IEncoder`, então a `Odometria` não muda; o `MotoresComEstimativa` implementa o `IMotores`, então quem aciona as rodas também não.

```cpp
DeslocamentoEstimado deslocamento(motoresDrv8833);
IMotores& motores = deslocamento.motores();      // quem aciona as rodas usa este, não o driver
// a cada 10 ms, na tarefa de navegação:
deslocamento.ciclo(10, odometria, leituraNova ? &leitura : nullptr);
bool poseValida = odometria.posicaoValida() && deslocamento.poseConfiavel();
```

| Regra | Comportamento |
|---|---|
| Estimativa | Cada roda anda a velocidade da `TABELA_VELOCIDADE` para a potência comandada vezes o tempo; abaixo do primeiro ponto, fica parada (zona morta) |
| Correção pela frente | Com parede a até 300 mm do sensor frontal, a posição é ajustada pela distância à parede |
| Correção pelas laterais | Quando um lado passa de parede para livre (ou o contrário) com o robô avançando, a posição é ajustada para a quina da parede, na fronteira de célula |
| Eixo corrigido | Só quanto o robô andou; o desvio lateral e o rumo são da #188 e da #190 |
| Proteções | Correção acima de 70 mm é descartada; durante um giro, o ToF não corrige |
| `pose_valida` | Fica `false` depois de 360 mm sem nenhuma correção, até a próxima |
| Telemetria | Campos `deslocamento` (`"estimado"` ou `"encoder"`) e `sem_correcao_mm`. O comando `Z` reposiciona o robô no centro da célula atual e reinicia o `DetectorObjetivo` |
| Objetivo | O `DetectorObjetivo` freia por `deslocamento.motores()`, para o estimador saber que o robô parou, e só declara a chegada com `poseConfiavel()` |
| Troca para o encoder real | `ENCODERS_INSTALADOS = true` em `ConfiguracaoDeslocamento.h`; nada mais muda |

### Limites deste modo

- **Mais deriva:** patinagem, bateria fraca, piso diferente ou uma tabela mal calibrada viram erro de posição, que só some na próxima referência do ToF (parede à frente ou quina lateral).
- **Sem velocidade medida:** a velocidade é a que a tabela supõe. Um motor travado ou uma roda patinando não aparecem na estimativa.
- **Sem inércia:** a roda para no instante do comando.
- **Giro grosseiro:** o giro vem da diferença de potência entre as rodas; o rumo confiável é o do giroscópio (#190).
- **Corredores longos:** enquanto a #379 não tratar "fora de alcance" como livre, uma leitura com um lado aberto para mais de 1,2 m é recusada e não corrige (8×4 e 12×4).

### Valores provisórios

Todos ficam em **`lib/deslocamento/src/ConfiguracaoDeslocamento.h`**, e cada um diz o que faz, de onde veio e como medir:

| Valor | Hoje | Como medir na bancada |
|---|---|---|
| `TABELA_VELOCIDADE` | 150 → 45, 400 → 120, 700 → 210, 1000 → 300 (potência → mm/s) | Etapa 2 da bancada abaixo: 2 s por ponto, medidos na régua; o menu imprime a tabela pronta para colar. Só com o limite de duty de 70% da #341 valendo, senão os mm/s ficam acima dos reais |
| `DISTANCIA_SENSOR_FRONTAL_AO_CENTRO_MM` | 50 | Régua do centro entre as rodas até a face do sensor frontal |
| `AVANCO_SENSORES_LATERAIS_MM` | 0 | Régua do centro até o eixo dos sensores laterais, para a frente |
| `DISTANCIA_FRONTAL_MAXIMA_PARA_CORRIGIR_MM` | 300 | Até onde o erro do sensor frontal fica pequeno (#175) |
| `LIMIAR_PAREDE_LATERAL_MM` / `HISTERESE_PAREDE_LATERAL_MM` | 120 / 40 | Usar os limiares da #379 |
| `CORRECAO_MAXIMA_MM` | 70 | Maior que a deriva entre duas referências, menor que meia célula |
| `DISTANCIA_MAXIMA_SEM_CORRECAO_MM` | 360 | Quanto o robô anda antes de errar a célula; aumentar com a tabela calibrada |

### Bancada do deslocamento sem encoder

Para conferir a estimativa com o robô montado (motores e ToF), use o menu de bancada (precisa de `pip install pyserial`):

```bash
./scripts/bancada_deslocamento.py          # escolhe a porta; ou --porta /dev/ttyUSB0 (COM5 no Windows)
```

**ATENÇÃO:** as etapas acionam os motores. Robô no chão, com espaço livre. **Ctrl+C freia na hora**, e cada movimento dura no máximo 10 s.

1. **Opção 1:** grava o firmware de bancada (`pio run -e bancada_deslocamento_devkit -t upload`).
2. **Opção 3:** roteiro completo. Em cada etapa o menu explica o que montar, aciona o robô e mostra o log ao vivo (posição estimada, célula, `pose_valida`, distância sem correção, ToF e cada correção aplicada), pede a medida da régua e dá APROVADO, REPROVADO ou OBSERVADO.
3. **Logs:** cada movimento vira um CSV numa pasta `bancada_deslocamento_<data>/`, junto com o `relatorio.md`, para registrar em `docs/07-testes/software.md`.
4. Ao terminar, grave de volta o firmware do robô: `pio run -e esp32_devkit -t upload`.

| Etapa | O que verifica |
|---|---|
| 1. Estado inicial | Modo estimado, ToF iniciados e pose (0, 0) Norte confiável |
| 2. Tabela de velocidade | Zona morta e cada ponto da tabela contra a régua (±10%); imprime a tabela medida para colar em `ConfiguracaoDeslocamento.h` |
| 3. Uma célula | ~180 mm sem correção: erro até ±18 mm e célula estimada certa |
| 4. Corredor com ToF | ~450 mm num corredor com parede no fim e uma abertura lateral: correção aplicada, erro até ±15 mm e pose válida |
| 5. Confiança | ~450 mm sem correção: `pose_valida` falso; `ZERAR` devolve a confiança |
| 6. Giro de 90° | Direção estimada Leste e giro real de 90 ± 20° |

Há ainda **movimento livre** (potência, duração e correção à escolha, com o log ao vivo) e **ver o estado atual**. Os critérios ficam no topo do script e são provisórios. O firmware também funciona direto no `pio device monitor -e bancada_deslocamento_devkit`: `AJUDA` lista `INFO`, `VEL`, `ZERAR`, `CORRECAO`, `ANDAR`, `GIRAR` e `LER`.

## Detecção do objetivo e conclusão do desafio

O `DetectorObjetivo` (`lib/navegacao`) identifica o instante em que o robô chega à célula de destino (canto diametralmente oposto à partida) a partir da pose estimada pela odometria ([#189](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/189), HU-07 / RF-07):

```cpp
DetectorObjetivo detector(DimensaoMapa::Labirinto4x4); // Objetivo em (3, 3)
// A cada ciclo da tarefa de navegação:
if (detector.processarChegada(pose, motores, &armazenamentoMapa)) {
  // Motores freados imediatamente e mapa final congelado
}
```

| Critério de aceite | Solução implementada |
|---|---|
| Chegada detectada na malha | `DetectorObjetivo::calcularObjetivo` determina a célula oposta (`linhas - 1, colunas - 1`) para 4x4 (`(3, 3)`), 8x4 (`(3, 7)`), 12x4 (`(3, 11)`) ou dimensões customizadas, comparando com a célula atual estimada pela odometria |
| Motores parados imediatamente | Ao detectar a chegada, aciona `motores.parar()` (freio elétrico instantâneo via DRV8833) e congela o estado de navegação |
| Congelamento do mapa final | `ArmazenamentoMapa::congelarMapa()` salva a imagem imutável das paredes exploradas para telemetria e persistência (HU-04) |
| Evento pontual na telemetria | `DetectorObjetivo::consumirEventoChegada()` sinaliza e consome a chegada pontual, fazendo `TelemetriaJson` incluir `"evento": "objetivo_alcancado"` em um único pacote serializado após a chegada, voltando a `null` nos pacotes subsequentes |

> [!NOTE]
> **Dimensão do labirinto em `main.cpp`:** a inicialização com `Labirinto4x4` no `main.cpp` (tanto em `detectorObjetivo` quanto em `armazenamentoMapa.iniciarCorrida`) é **provisória** para bancada e testes iniciais. Em labirintos 8x4 ou 12x4 a chegada só é detectada se o tamanho correto for configurado. A seleção definitiva do tamanho será recebida dinamicamente no início da corrida.
>
> **Sincronização entre tarefas:** `processarChegada`, `consumirEventoChegada` e `resetar` acessam o estado de detecção e odometria sob a seção crítica `travaOdometria`, garantindo thread-safety entre `tarefaNavegacao` (10 ms) e `tarefaTelemetria` (100 ms).
>
> **Arquitetura dos detectores:** atualmente coexistem duas instâncias (`Navegacao::detector_` para planejamento BFS/Flood Fill e `detectorObjetivo` em `main.cpp` para o laço do firmware). Ambas serão unificadas e a API de construtores será simplificada quando `Navegacao` for incorporada diretamente ao laço da tarefa FreeRTOS.

### Largada em qualquer célula

O robô pode ser posto em **qualquer célula** do labirinto, sem saber qual nem o tamanho do labirinto (4×4, 8×4 ou 12×4). A única exigência é estar **virado para o Norte do labirinto**, o mesmo lado da largada oficial em (0, 0). Com a direção livre, não há solução: um labirinto girado 90° mostra as mesmas paredes ao robô, e o "canto do objetivo" passaria a ser outro canto. O objetivo continua o canto Nordeste, (3, colunas − 1).

O modo vem da macro `MICROMOUSE_LARGADA_EM_QUALQUER_CELULA`, ligada (`=1`) no ambiente `esp32_devkit`. Com `=0`, volta a largada fixa em (0, 0). Nos testes `native`, o modo é pedido pela configuração (`ConfiguracaoExecucao::largadaEmQualquerCelula`).

| Etapa | Como funciona |
|---|---|
| Começo | O `CicloNavegacao` troca o mapa pelo **mapa de exploração** de 7 × 23 células (`DimensaoMapa::Exploracao`) e põe o robô no meio dele, em (3, 11). Qualquer posição real da largada cabe nele. A odometria fica nesse referencial a corrida toda |
| Hipóteses | O `LocalizadorLargada` (`lib/navegacao`) começa com as 96 explicações possíveis: 4 linhas × (4 + 8 + 12) colunas de largada |
| Descarte | A cada célula percebida, descarta a hipótese em que (1) alguma célula visitada fica fora do labirinto, (2) alguma parede vista como livre fica no perímetro ou (3) alguma célula do labirinto fica inalcançável pelas paredes já vistas (labirinto de micromouse não tem célula isolada; se essa regra descartar todas, ela é desligada) |
| Exploração | O Flood Fill vai ao objetivo **ainda não visitado** mais próximo entre os das hipóteses vivas (`Navegacao::definirObjetivos`). Os caminhos até eles passam pelas paredes desconhecidas do perímetro, e vê-las descarta as hipóteses erradas |
| Localização | Quando sobra uma hipótese, ou quando o robô está na célula que é o objetivo de todas, o ciclo monta o mapa real com as paredes já vistas (`LocalizadorLargada::mapaReal`), passa a navegação para ele e converte a pose da odometria para o labirinto (`poseNoLabirinto`). Daí em diante, a corrida é a normal |
| Recomeço | Se o mapa deixar de fazer sentido (nenhuma hipótese sobra, ou nenhum objetivo possível é alcançável), a exploração recomeça da célula atual com o mapa limpo, até `RELARGADAS_MAXIMAS` (3) vezes. Acontece quando a estimativa do deslocamento erra uma célula e grava uma parede no lugar errado. A direção continua valendo, porque vem do giroscópio |
| Telemetria e chegada | Antes de o robô se localizar, `pose_valida` sai `false` e o `detectorObjetivo` não age. Depois, ambos usam a pose convertida e o tamanho descoberto |
| Tamanho no banco | A corrida nasce como 4x4 (o padrão do firmware), para o painel já ver o robô na espera. Quando o robô se localiza, a tarefa de rede informa o tamanho que ele descobriu (`POST /corridas/{id}/labirinto`), o banco troca o labirinto da corrida e renumera a tentativa, e **só então** a telemetria passa a sair (uma posição fora da malha 4x4 faria o banco recusar o lote). Falha de rede repete a cada 2 s; recusa do banco (`409`) é registrada (`falha_definir_labirinto`) e não repete. O `Z` (robô recolocado) refaz o processo |
| Calibração do boot | Sem parede a uma distância conhecida, calibra só o giroscópio (`REFERENCIAS_TOF_SEM_PAREDE`): os ToF ficam sem correção de desvio |

Duas largadas podem levar ao mesmo canto sem que o robô saiba o tamanho exato: largar em (0, 1) de um 4×4 e em (0, 5) de um 8×4, por exemplo. Ao chegar a esse canto, o robô para (ele é o objetivo nos dois casos) e adota a hipótese de menos colunas para o mapa da telemetria. No 4×4, o único labirinto montado, essa escolha é a certa.

Na simulação (`test_integracao_execucao`, testes `test_largada_em_qualquer_celula_*`), o robô larga de cada célula dos três labirintos de exemplo:

| Cenário | Chegaram | Tempo médio | Pior tempo |
|---|---|---|---|
| 4×4, robô ideal | 16 de 16 | 56 s | 96 s |
| 8×4, robô ideal | 32 de 32 | 37 s | 78 s |
| 12×4, robô ideal | 48 de 48 | 43 s | 101 s |
| 4×4, rodas 8% e 3% mais lentas, com detecção de colisão | 16 de 16 | 82 s | 141 s |

O último cenário é o robô imperfeito: as rodas desiguais acumulam erro na estimativa sem encoder, e a localização faz o robô andar mais que na largada conhecida (média de 18 s no mesmo cenário). Nele, nenhuma largada encostou nas paredes. Esses números são da simulação, com paredes que não bloqueiam o robô; no robô real, a precisão do giro (folga de 6 mm, veja `test_folga_do_giro_no_lugar`) e da estimativa decidem.

### Telemetria e compatibilidade com o banco de dados

O serializador `TelemetriaJson` (`lib/comunicacao`) gera payloads compatíveis com a tabela `telemetria` do Supabase e diagnósticos de bancada:

| Campo JSON | Tabela `telemetria` (Supabase) | Descrição |
|---|---|---|
| `numero_sequencia` | `numero_sequencia` (INT) | Sequencial monotônico incremental |
| `posicao_linha` | `posicao_linha` (INT) | Coordenada atual da linha na malha |
| `posicao_coluna` | `posicao_coluna` (INT) | Coordenada atual da coluna na malha |
| `orientacao` | `orientacao` (VARCHAR(2)) | Letra da direção: "N", "S", "L", "O" |
| `velocidade` | `velocidade` (FLOAT) | Velocidade linear instantânea (m/s) |
| `tensao_bateria` | `tensao_bateria` (FLOAT) | Tensão instantânea da bateria (V) |
| `evento` | `evento` (VARCHAR(30)) | Evento pontual (`"objetivo_alcancado"`, `"colisao"` ou `null`) |

Campos diagnósticos adicionais (`esq_pulsos`, `dir_pulsos`, `esq_mm`, `dir_mm`, `medio_mm`, `pose_valida`, e também os do ToF, do boot e do I²C, como `i2c_falhas` e `i2c_reinicios`) são úteis para calibração de bancada e scripts de teste (como `calibrar_deslocamento_18cm.py`), e podem ser descartados pelo gateway antes da inserção no banco de dados.

## Detecção de colisão e recuperação (#192)

Se o robô bate numa parede que não viu, ele detecta a batida, recua até o centro da célula e volta a perceber e decidir, **sem perder o mapa nem a posição** da navegação (HU-17). A lógica fica em `lib/execucao` e é testada no computador; só a leitura do acelerômetro é do hardware.

| Peça | Onde | O que faz |
|---|---|---|
| `IAcelerometro` | `lib/hal` | `lerAceleracaoPlano(ax, ay)`: aceleração nos eixos X e Y do chão, em mg |
| `DetectorColisao` | `lib/execucao` | Percebe a colisão por **impacto** (pico de aceleração) ou por **frente parada** (ToF) e a avisa uma vez |
| `RegistradorPotencia` | `lib/atuacao` | Camada de fora de `motoresTracao`: guarda a última potência comandada, que a detecção compara com o movimento |
| `ExecutorMovimentos::iniciarRecuo` | `lib/execucao` | Recuo em linha reta, de ré, segurando o rumo pelo giroscópio |
| `EstadoCiclo::Recuperando` | `lib/execucao` | Etapa do `CicloNavegacao` entre a batida e a nova percepção |

**Como a colisão é percebida.** Duas evidências independentes, ligadas só com o robô sendo conduzido (avançando, girando ou realinhando; parado ou em recuperação a detecção fica desligada, para um robô erguido ou empurrado à mão não contar):

- **Impacto (IMU):** a aceleração no plano se afasta da referência de repouso por `LIMIAR_IMPACTO_MG` (1 g) ou mais. A referência é uma média lenta das leituras calmas, então a inclinação do sensor e o zero dele não contam, e um impacto não vira o "novo repouso".
- **Frente parada (ToF):** potência alta por 500 ms e nem o ToF frontal nem o giroscópio mostram movimento (a mesma regra da `ProtecaoMotorTravado`, #341). Uma frente além do alcance do ToF (leitura no máximo, 1200 mm) não conta: ela também não muda andando por um corredor longo, como o do 12×4.
- A detecção por encoder parado fica para quando os encoders existirem.

**O que o ciclo faz.** Com `EntradaCiclo::colisao` e o robô em movimento:

1. Cancela o movimento, freia e esquece o passo planejado.
2. **Recuperando:** recua até o centro da célula pela odometria (no mínimo 10 mm, no máximo 40 mm). Com a parede da frente à vista, termina antes, quando o ToF mostra o robô a 84 mm dela. O rumo alvo volta ao da direção atual, também depois de um giro interrompido.
3. Volta a **Percebendo** na mesma célula e decide de novo.

**Mapa e posição.** A célula e a direção da navegação não mudam. A única escrita no mapa é a parede da frente, e só quando a batida **se repete** avançando na mesma célula e direção, o robô está onde a batida na parede da própria célula acontece (odometria na mesma célula, a 10–70 mm além do centro) e o ToF frontal não mede a frente livre. Uma batida isolada só recua e percebe de novo: se a percepção vê a parede, o mapa a grava como sempre. Depois de `COLISOES_SEGUIDAS_MAXIMAS` (4) colisões sem concluir uma célula, o ciclo pára em `Falha` (`colisoes_seguidas`).

**Telemetria.** Cada colisão sai no log como `{"status":"colisao","tipo":"impacto","desvio_mg":...}` e como o evento `colisao` da telemetria (um evento por amostra: a chegada ao objetivo vai primeiro, e cada colisão pendente espera a sua amostra).

**Valores provisórios**, para conferir na bancada (`ConfiguracaoColisao.h` e `ConfiguracaoImu.h`):

| Parâmetro | Valor | Como ajustar |
|---|---|---|
| `LIMIAR_IMPACTO_MG` | 1000 mg | Bata o robô devagar contra a parede e veja `desvio_mg` no log; fique entre o maior desvio andando sem bater e o menor batendo |
| `FAIXA_ACELEROMETRO` | ±4 g | Se o pico saturar (4000 mg), suba a faixa |
| Filtro do sensor | 42 Hz (o mesmo do giroscópio) | Uma batida curta pode sair atenuada; se faltar sensibilidade, aumente a banda do filtro |
| `RECUO_COLISAO_MM` e `RECUO_MINIMO_COLISAO_MM` | 40 e 10 mm | Confira onde o robô para depois do recuo |
| Eixos do acelerômetro | qualquer | A detecção usa só o módulo no plano: o sinal e a orientação dos eixos não importam. O sensor tem que estar plano (a gravidade fora de X e Y) |

**Limites.** O recuo corrige a posição ao longo do eixo só até onde a odometria e o ToF frontal permitem. Depois de uma batida num giro, o rumo é refeito pelo giroscópio no giro seguinte, e não no recuo. A colisão lateral (raspar numa parede sem bater de frente) é detectada pelo impacto, mas o robô só recua e percebe de novo: não grava parede lateral.

## Sensores de distância (VL53L0X)

Na Rev 2.0 do hardware, o LiDAR deu lugar a 3 VL53L0X no I²C (esquerdo, frontal e direito). O `TofVl53l0x` (`lib/drivers_esp32`) implementa o `ISensorDistancia`, então mapa, percepção e navegação não mudaram ([#344](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/344)). A regra de validade fica no `CombinadorTof` (`lib/tof`), testado no `native`; a biblioteca `pololu/VL53L0X` só entra nos ambientes da placa (`esp32_devkit` e as bancadas).

```cpp
Wire.begin(pinos::I2C_SDA, pinos::I2C_SCL);   // barramento compartilhado com o MPU6050
TofVl53l0x tof(Wire, {pinos::XSHUT_FRONTAL, pinos::ENDERECO_TOF_FRONTAL},
               {pinos::XSHUT_ESQ, pinos::ENDERECO_TOF_ESQ},
               {pinos::XSHUT_DIR, pinos::ENDERECO_TOF_DIR});
tof.iniciar();                                // XSHUT um por vez e endereços 0x31, 0x30, 0x32

DistanciasLaterais d;
if (tof.lerDistanciasLaterais(d)) { /* os 3 sensores respondendo, medidas recentes e limitadas à faixa */ }
tof.amostra(Lado::Frente);                    // medida bruta, estado e instante, mesmo com a leitura recusada
```

| Regra | Comportamento |
|---|---|
| Inicialização | Os 3 XSHUT em nível baixo; cada sensor é solto, inicializado e recebe o endereço antes do próximo. Sensor que não responde fica em reset (`sensorIniciado(lado)` diz quais iniciaram) |
| Leitura | Nunca espera medida: só lê os sensores que já têm medida pronta. A leitura vale com os 3 respondendo e a amostra mais antiga com até 100 ms |
| Fora da faixa | Não recusa a leitura: a medida sai limitada à faixa, como a percepção (#379) trata. `ForaDeAlcance` (acima de 1200 mm, inclui os 8190 mm "sem alvo") vira 1200 mm, lado livre; `AbaixoDoMinimo` (menos de 30 mm) vira 30 mm, parede muito perto. O valor bruto continua em `amostra(lado)` |
| Recusa | `false` com algum sensor em `Falha`, sem nenhuma medida ou parado há mais de 100 ms |
| Idade | `idadeUltimaLeituraMs()`: idade do sensor mais atrasado, para a navegação não repetir dado antigo |
| Referência | Distância a partir da face de cada sensor; a geometria do robô e os limiares ficam na percepção ([#379](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/379)) |

Os parâmetros estão em `lib/tof/src/ConfiguracaoTof.h` e são **provisórios** até a bancada ([#175](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/175)). A telemetria serial do `main.cpp` traz os campos `tof_frente_mm`, `tof_esq_mm`, `tof_dir_mm`, `tof_valida` e `tof_idade_ms`.

No computador, o `TofSimulado` (`lib/simulacao`) faz o papel do driver: gera a amostra bruta de cada sensor no `LabirintoSimulado` (distância da face, 30 mm mais perto que o centro, e 8190 mm sem alvo além de 1200 mm) e a passa pelo `CombinadorTof`. `forcarAmostra(lado, mm)` troca a próxima amostra de um lado (por exemplo, sensor encostado) e `simularFalha(lado, true)` faz um sensor parar de responder. O `test_integracao_tof` explora os labirintos 4×4, 8×4 e 12×4 por essa cadeia, mais um 12×4 com corredores longos que só se fecha com o "sem alvo" tratado como livre, e confere que o mapa final é igual ao labirinto.

### Bancada geral: menu de sensores e motores

Para conferir o robô montado (sensores, motores, encoders, bateria e telemetria) sem escrever código, grave o firmware de bancada geral e use o menu pelo monitor serial. Ele usa os mesmos drivers do robô (`TofVl53l0x`, `ImuMpu6050` e `MotoresDrv8833`) e a pinagem do `Pinos.h`.

```bash
pio run -e bancada_geral_devkit -t upload && pio device monitor -e bancada_geral_devkit
```

**Guia completo, para Windows, macOS e Linux, com instalação, solução de problemas e exemplos de diagnóstico:** [Guia da bancada geral](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/blob/documentacao/docs/07-testes/guia-bancada-geral.md). Digite só a tecla do menu, sem Enter. Abrir o monitor reinicia a placa e o menu aparece sozinho; Enter mostra o menu de novo (para sair do monitor, `Ctrl+C`).

| Tecla | O que faz |
|:-:|---|
| `t` | **Autoteste**: confere o I²C, os 3 ToF, o MPU6050 e os encoders parados e mostra `[OK]` ou `[FALHA]` com a dica de cada item. Não aciona motor |
| `1` | Varredura I²C: lista quem responde e compara com o esperado (`0x30`, `0x31`, `0x32` e `0x68`) |
| `2` | Reinicia os 3 ToF e o MPU6050 e diz qual não respondeu |
| `3` / `4` | ToF: uma leitura / leitura contínua dos 3 sensores, em mm ou com o estado (fora de alcance, falha) |
| `5` / `6` | MPU6050: uma leitura / leitura contínua do giro Z e da aceleração X e Y |
| `7` | Abre o menu de motores |
| `8` | Mostra a pinagem em uso |
| `9` / `0` | Encoders: contagem contínua dos dois (gire a roda à mão) / zera a contagem |
| `i` | **Teste integrado**: liga os dois motores por 5 s e lê ToF, MPU6050 e encoders ao mesmo tempo. Mostra se os dois giram juntos, se o PWM derruba algum sensor e quanto a bateria cai |
| `r` | Reinicia a placa por software (não precisa do botão RESET) |

Os testes `t` e `i` terminam com uma linha `REGISTRO: ...` com os números e o veredito, para colar direto no registro de testes (`docs/07-testes/hardware.md`).

No menu de motores, as teclas `1` a `8` acionam o motor esquerdo, o direito, os dois e os giros no lugar, para a frente e para trás; `c` abre o modo contínuo (até 60 s): o motor fica ligado e a tela mostra os pulsos e a velocidade ao vivo, e dá para trocar o motor (`e`, `d`, `b`), o sentido (`r`) e a potência (`+`, `-`) sem parar; qualquer outra tecla freia; como o programa (pela UART) não percebe o monitor fechar, então o modo pede a tecla `m` a cada 10 s e, sem ela, freia sozinho; `9` e `a` fazem uma rampa no motor esquerdo ou no direito (sobe a potência de 100 a 1000 em degraus de 0,3 s e diz em qual a roda começou a girar, pelo encoder); `+` e `-` mudam a potência (100 a 1000, começa em 300), `l` e `k` mudam o limite de duty (de 10% a 100%, começa nos 70% do robô; o multímetro no motor lê duty × VM, então com VM de 6 V e 70% o máximo é 4,2 V, e acima disso é só para teste) e `0` volta. Cada teste dura no máximo 2 s (a rampa, até 6 s) e qualquer tecla freia os motores. Com VM de 5 V, a potência 300 equivale a um duty de só 21% (cerca de 1 V no motor), que costuma ficar abaixo da zona morta do N20: se a roda não gira, suba a potência ou use a rampa. Ao fim de cada teste, o programa mostra os pulsos de cada encoder e compara o sinal com o do comando: sem pulsos, sinal coerente ou **sinal oposto** (nesse caso, se a roda andou ao contrário o motor está invertido; se andou para o lado certo, o encoder está com A e B trocados). Os motores ficam freados no boot e fora desse menu.

> **Segurança:** faça o primeiro teste de motor com as rodas fora do chão. A potência 1000 já fica limitada pelo driver ao duty de `LIMITE_DUTY_MOTORES_MILESIMOS` (`ConfiguracaoMotores.h`).

Os encoders usam a mesma inversão do `main.cpp` (esquerdo normal, direito invertido) e entradas com pull-up: o sinal dos canais A e B não pode passar de 3,3 V. Esse programa só compila e roda na placa, então não tem teste automatizado; o CI confere que ele compila (`pio run -e bancada_geral_devkit`).

Além das teclas acima, o menu principal tem `a` (tensão da bateria pelo divisor do GPIO34) e `w` (telemetria, com os testes de operação remota `o` e do painel `k`); o autoteste confere também a bateria, e os testes de motor mostram a queda da bateria. No reset, o GPIO14 (IN4 do motor direito) emite um pulso PWM curto, e a roda direita pode dar um tranco (veja [Tranco no boot](#tranco-no-boot)).

##### Telemetria na bancada (tecla `w`)

O firmware do robô só cria a corrida depois da calibração, que exige o autoteste dos sensores. A tecla `w` abre um submenu que testa o Wi-Fi e a gravação no banco sem depender dos sensores, com o mesmo cliente HTTP (`EnvioHttpSupabase`) do robô. Antes de gravar, copie `include/credenciais.exemplo.h` para `include/credenciais.h` (o Git ignora o arquivo), preencha os campos e, na bancada, use `CREDENCIAL_SEM_VALIDAR_CERTIFICADO 1`. Sem o arquivo, o firmware compila e o Wi-Fi funciona pela tecla `p` (escolher a rede pela serial), mas as teclas que falam com o banco explicam o que falta.

| Tecla | O que faz |
|---|---|
| `a` | Fluxo completo: Wi-Fi, DNS, criar corrida, enviar lote, reenviar o lote (confere que não duplica) e encerrar. Termina com `RESULTADO` |
| `p` | **Escolher a rede pela serial:** varre as redes, mostra as 20 de sinal mais forte numeradas e pede o número (ou o nome exato) e a senha, que aparece como `*`. Conectando, pergunta se salva a rede na flash da placa (NVS): salva, ela é a principal da bancada a cada boot, no lugar da principal do `credenciais.h`; a reserva do `credenciais.h` continua valendo. Não precisa regravar a placa. O firmware do robô não lê essa rede |
| `f` | Esquece a rede salva pela tecla `p` e volta à principal do `credenciais.h` |
| `w` / `d` | Conecta no Wi-Fi (mostra a rede, principal ou reserva, o IP e o sinal) / resolve o nome do Supabase |
| `c` / `l` / `r` / `e` | Cria a corrida / envia 5 amostras de teste / reenvia o último lote / encerra como `nao_concluida` |
| `b` | **Teste de reenvio com queda de Wi-Fi (#478):** amostras (1 por segundo) pelo `ControladorEnvio` do robô até o Wi-Fi cair e voltar: quando quiser, desligue os hotspots (a principal e a reserva) por cerca de 30 s e religue. O teste termina 15 s depois de o Wi-Fi voltar (pelo menos 60 s, no máximo 5 min). No fim, confere as quedas e o tempo sem conexão deste teste, as contagens (confirmadas, existentes, descartadas, perdidas, reenvios), dá a consulta SQL para conferir o banco e a linha `REGISTRO` |
| `v` | **Varredura (#491):** lista as redes de 2,4 GHz que a placa enxerga e marca a principal e a reserva do `credenciais.h`. Avisa quando o nome só bate sem diferenciar maiúsculas (o hotspot do iPhone se chama `iPhone`, e `Iphone` não conecta) |
| `m` | **Sinal ao vivo (#491):** a cada 0,5 s mostra a rede, o RSSI (bom a partir de -67 dBm, aceitável até -75, fraco até -80, crítico abaixo) e o mínimo, a média e o máximo. Segue reconectando como o robô: desligue o hotspot principal e a troca para a reserva aparece na tela. Qualquer tecla para e imprime a linha `REGISTRO: sinal` |
| `n` | **Corrida sem rede (#491):** cria a corrida, desliga o Wi-Fi, põe 600 amostras (10 min a 1 por segundo) no buffer do robô, religa o Wi-Fi e espera tudo chegar e a corrida encerrar. Nada pode se perder. Termina com a consulta SQL e a linha `REGISTRO: sem_rede` |
| `x` | **Buffer cheio (#478):** o mesmo, com 650 amostras. As 50 mais antigas têm de ser descartadas (`perdidas no buffer 50`) e o banco fica com as sequências 51 a 650 |
| `s` / `0` | Status (com as redes do `credenciais.h` e as trocas de rede) / volta ao menu principal |

Cada etapa sai como `[OK]` ou `[FALHA]`, com o código HTTP, a resposta do servidor e a dica do que conferir (senha, 2,4 GHz, token, função não publicada, migração não aplicada). **Grava linhas reais no banco do `credenciais.h`**: use o projeto de testes ou apague a corrida depois. O ESP32 não enxerga redes de 5 GHz; o hotspot do celular precisa estar em 2,4 GHz.

Em `n` e `x`, as amostras são geradas em poucos segundos (o `tempo_decorrido_ms` de cada uma simula 1 por segundo): o buffer conta amostras, não tempo, e o teste não precisa durar 10 minutos. Para uma corrida em tempo real sem rede, use `b` com os dois hotspots desligados.

#### Como acrescentar um componente ao menu

A bancada é uma ferramenta de equipe: ao mudar um driver, um pino ou a arquitetura de um componente, atualize também o menu, para ele continuar testando o que o robô usa.

1. **Reuse o driver do robô** (`lib/drivers_esp32`) e os pinos do `Pinos.h`. A bancada não define pinos próprios: assim, uma mudança de pino aparece nela automaticamente.
2. **Crie o objeto no topo** de `src/bancada/bancada_geral.cpp`, como os de `imu`, `tof` e `encoderEsq`, e inicie-o no `setup()`.
3. **Escreva uma função por teste**, no `namespace` anônimo, que imprima o resultado em uma ou poucas linhas, sem acentos (alguns terminais do Windows quebram caracteres acentuados).
4. **Ligue uma tecla** em `executarPrincipal()` (ou em `executarMotores()`, se for atuador) e descreva-a em `imprimirMenuPrincipal()`. Funções que ficam em laço devem terminar com `teclaPressionada()`.
5. **Se o componente se move ou esquenta**, limite a duração (como `DURACAO_TESTE_MOTOR_MS`), freie no fim e deixe qualquer tecla interromper.
6. **Se for um sensor**, inclua um item em `autoteste()` com `registrar(...)`, informando a dica de diagnóstico para o caso de falha.
7. Rode `pio run -e bancada_geral_devkit` (sem warnings), teste na placa, descreva a tecla na tabela acima e no guia da bancada.

Exemplo: ler um pino digital novo `PINO_EXEMPLO` (declarado no `Pinos.h`):

```cpp
void lerPino() {
  Serial.printf("Pino de exemplo: %s\n", digitalRead(pinos::PINO_EXEMPLO) == LOW ? "baixo" : "alto");
}
// em executarPrincipal(): case 'p': lerPino(); break;
// em imprimirMenuPrincipal(): Serial.println(" p  pino de exemplo");
```

### Bancada geral sem cabo: telnet e gravação pelo Wi-Fi

Com uma rede salva (tecla `p`) ou no `credenciais.h`, a bancada geral liga o Wi-Fi já no boot e, ao conectar, abre dois serviços e imprime o IP no monitor:

| Serviço | Como usar |
| :--- | :--- |
| **Telnet** (porta 23) | Espelha tudo que a serial mostra e aceita as mesmas teclas do menu. `pio device monitor --port socket://IP:23` (manda cada tecla na hora) ou `nc IP 23` (precisa de Enter depois da tecla). Um cliente por vez. |
| **OTA** (gravação sem cabo) | Depois de gravar uma vez por cabo, grave de novo pelo Wi-Fi: `pio run -e bancada_geral_devkit_ota -t upload --upload-port IP` (ou `micromouse.local`). Senha padrão `micromouse` (`MICROMOUSE_SENHA_OTA`). |

O computador precisa estar na mesma rede da placa; alguns hotspots isolam os aparelhos entre si (nesse caso, use o notebook no mesmo hotspot). A tecla `s` do submenu de telemetria mostra o IP e se há cliente conectado. O telnet não tem senha: use só na rede do laboratório e com as rodas fora do chão. Os motores são freados no começo da gravação OTA. O telnet existe só no `bancada_geral_devkit`. O robô também tem OTA: depois de uma gravação por cabo, ou de uma feita pela bancada geral, grave o robô pelo Wi-Fi com `pio run -e esp32_devkit_ota -t upload --upload-port IP`. Quando a gravação começa, os motores são travados; só grave com o robô parado.

#### Teste de operação remota (submenu de telemetria, tecla `o`)

Confere, na bancada, o que o robô precisa fazer na pista: andar, continuar conectado ao computador e mandar a telemetria ao banco. O teste:

1. Conecta o Wi-Fi e espera o computador conectar por telnet (`nc IP 23`).
2. Cria uma corrida no banco **de verdade** (use o projeto Supabase de testes) e espera o comando `G` **pelo telnet** (um `G` pela serial é recusado).
3. Liga os dois motores por 15 s. Nesse tempo, o laço de controle gira a cada 10 ms lendo ToF, MPU6050 e a bateria, gera 1 amostra por segundo (com a tensão da bateria) e a envia ao banco por uma tarefa de rede à parte, como no robô. `X` ou qualquer tecla freia na hora.
4. Encerra a corrida, espera o buffer esvaziar e dá o veredito.

| Item conferido | O que reprova |
|---|---|
| O comando do telnet ligou os dois motores | Rodas sem pulso depois do `G` |
| O telnet ficou conectado | O cliente caiu com o robô andando |
| O Wi-Fi não caiu | Queda de Wi-Fi com os motores ligados (ruído ou queda de tensão) |
| O laço de controle nunca passou de 100 ms | A rede (HTTPS espera o servidor por vários segundos) prendeu o controle |
| Telemetria | Amostra perdida, ou o banco gravou menos que o gerado |
| Corrida encerrada | O servidor não fechou a corrida a tempo |
| ToF e MPU6050 sem falhas | Ruído do Wi-Fi transmitindo junto com o motor |
| Queda da bateria de até 1 V | A fonte não aguenta motores e Wi-Fi juntos |

#### Teste do painel (submenu de telemetria, tecla `k`)

Confere o canal painel ↔ robô com o mesmo cliente HTTPS do robô. Antes, publique a função `robo` e aplique a migração dos comandos e logs (veja o README do backend). O teste:

1. Conecta o Wi-Fi e busca o comando a cada 1,5 s por até 60 s. Nesse tempo, clique em INICIAR, PARAR ou ZERAR no painel (ou use o `curl` do README do backend).
2. Confere que o comando chegou, que a busca seguinte **não** o traz de novo (entrega uma só vez) e que nenhuma busca levou mais de 2,5 s.
3. Envia 3 linhas de log (`{"status":"teste_bancada",...}`) e dá o veredito. No painel, o bloco de logs deve mostrar as 3 linhas.

Uma resposta `401` é o `DEVICE_TOKEN` errado; `404`, a função `robo` não publicada; `5xx`, a migração não aplicada. A linha `REGISTRO: painel | ...` resume os números.

A linha `REGISTRO: operacao_remota | ...` resume os números para o relatório de testes. No banco, confira com `select count(*), min(tensao_bateria), max(tensao_bateria) from telemetria where corrida_id = N`.

### Bancada dos VL53L0X

Para conferir o driver no hardware montado, junto com a eletrônica, use o menu de bancada (precisa de `pip install pyserial`):

```bash
./scripts/bancada_tof.py                   # escolhe a porta; ou --porta /dev/ttyUSB0 (COM5 no Windows)
```

1. **Opção 1:** grava o firmware de bancada (`pio run -e bancada_tof_devkit -t upload`). Ele mantém os motores freados o tempo todo.
2. **Opção 3:** roteiro completo, com APROVADO, REPROVADO ou OBSERVADO em cada verificação, e um relatório em Markdown no fim, para registrar em `docs/07-testes/software.md`.
3. Ao terminar, grave de volta o firmware do robô: `pio run -e esp32_devkit -t upload`.

O CI compila o `bancada_tof_devkit` junto com o firmware do robô e roda os testes do menu (`scripts/testes/test_bancada_tof.py`), que conferem cada etapa com respostas falsas da placa, sem hardware nem `pyserial`. Para rodar localmente: `python3 -m unittest discover -s scripts/testes -v`.

| Etapa | O que verifica |
|---|---|
| 1. Fiação | Cada XSHUT liga só o seu sensor, que aparece sozinho no 0x29 |
| 2. Inicialização | Os 3 sensores iniciam em 0x30, 0x31 e 0x32, e o 0x29 fica livre |
| 3. Taxa e tempo | 20 a 40 Hz por sensor, leitura em até 5 ms e ≥ 95% de leituras válidas |
| 4. Régua | Média, erro e desvio contra distâncias medidas (tolerância de ±10 mm ou ±5%) |
| 5. Fora da faixa | Sensor sem alvo e sensor encostado: leitura válida, limitada a 1200 mm ou 30 mm, com o motivo na amostra |
| 6. Sensor ausente | Um sensor desconectado (com a placa desligada) não impede os outros |

Os critérios ficam no topo do script e são provisórios. O firmware de bancada também funciona direto no monitor serial: `pio device monitor -e bancada_tof_devkit` e o comando `AJUDA` listam `SCAN`, `ISOLAR`, `INIT`, `LER`, `FLUXO` e `ESTAT`; cada resposta é uma linha JSON.

## Boot e autoteste

Na Rev 2.0, o robô só libera os motores depois de encontrar os 4 dispositivos do I²C ([#50](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/50)). A sequência do `setup()`:

1. Motores freados e **travados** (`MotoresComTrava`): travado, todo comando de potência vira freio.
2. `Wire.begin` e `tof.iniciar()`: os 3 VL53L0X saem do reset um por vez e recebem 0x30, 0x31 e 0x32 (#344).
3. `AutotesteBoot::verificar`: varre de 0x08 a 0x77 e confere os ToF esquerdo (0x30), frontal (0x31) e direito (0x32) e o MPU6050 (0x68, com o `WHO_AM_I` = 0x68).
4. Aprovado, `motoresComTrava.liberar()`; com qualquer falha, os motores ficam travados **até reiniciar** e o log diz o que falhou.
5. A linha `{"tipo":"boot",...}` sai no log, e as tarefas sobem mesmo com falha.

```cpp
MotoresComTrava motoresComTrava(motores);            // quem aciona as rodas usa este, não o driver
ResultadoBoot r = autoteste.verificar(barramento, {tofEsqIniciado, tofFrenteIniciado, tofDirIniciado});
if (r.aprovado()) { motoresComTrava.liberar(); }
```

No `main.cpp`, cada camada dos motores tem o próprio nome (`motores` é o driver, `motoresComTrava` a trava) e a navegação aciona as rodas só por `motoresTracao`, uma referência à camada de fora. Ordem combinada quando as outras camadas entrarem: `MotoresComTrava` (#50) → `MotoresComProtecao` (#341) → `MotoresComEstimativa` (#380) → `MotoresDrv8833`. O `motores.iniciar()` é a primeira linha do `setup()`, para frear antes de tudo.

| Situação | Estado no relatório | Libera os motores? |
|---|---|---|
| Dispositivo responde no endereço esperado | `ok` | Sim, se os 4 estiverem `ok` |
| Ninguém no endereço | `ausente` | Não |
| ToF responde, mas o driver não conseguiu configurá-lo | `nao_iniciou` | Não |
| Algo no 0x68 com outro `WHO_AM_I` (ou sem leitura) | `nao_identificado` | Não |
| Algo no 0x29: um ToF ficou no endereço de fábrica | `tof_0x29: true` | Não |
| Outro endereço qualquer | `inesperados` (só aviso) | Sim |
| Boot acima de 2 s (RNF-09) | `no_prazo: false` (só aviso) | Sim |

Exemplo do relatório:

```json
{"tipo":"boot","ok":false,"motores_liberados":false,"falhas":"tof_frontal","boot_ms":412,"prazo_ms":2000,"no_prazo":true,"dispositivos":{"tof_esquerdo":"ok","tof_frontal":"ausente","tof_direito":"ok","mpu6050":"ok"},"tof_0x29":false,"mpu6050_who_am_i":104,"inesperados":[],"inesperados_total":0}
```

**A linha do boot se perde se ninguém estiver lendo a serial no reset** (por exemplo, no robô sem computador). Por isso a telemetria repete `boot_ok`, `boot_falhas` e `boot_ms` em todo pacote, e o comando `B` no monitor serial reimprime o relatório.

O `boot_ms` é o `millis()` no fim do `setup()`, contado desde o início do programa: a ROM e o bootloader do ESP32 rodam antes e ficam de fora. Para o tempo desde o ligar, meça na bancada.

Os parâmetros ficam em `lib/inicializacao/src/ConfiguracaoBoot.h`. O `WHO_AM_I` esperado é **provisório**: módulos com clone do MPU6050 respondem outro valor (0x70, 0x72, 0x98); se a bancada mostrar um desses em `mpu6050_who_am_i`, confirme com a eletrônica e troque lá. O boot confere o barramento uma vez; durante a corrida, quem cuida das falhas é a seção seguinte.

## Falha do I²C durante a corrida

Com o robô andando, um mau contato, um tranco ou uma queda de tensão podem tirar do barramento um dos 4 dispositivos (os 3 VL53L0X e o MPU6050). O firmware detecta a falha em cada um, repete a leitura, reinicia o dispositivo que falhou e para os motores enquanto a falha durar ([#241](https://github.com/fcte-pi1/2026_2_PI1_Grupo01_Hilmer/issues/241)). A lógica fica em `lib/falhas`, testada no computador (`test_falhas_i2c`, e a corrida inteira com falhas no `test_integracao_falhas_i2c`); o `main.cpp` só liga as peças às tarefas.

**O que conta como falha.**

| Dispositivo | Falha | Não é falha | Quem avalia |
|---|---|---|---|
| VL53L0X | Não respondeu no I²C (amostra `Falha` no `CombinadorTof`) ou ficou mais de `IDADE_MAXIMA_LEITURA_TOF_MS` (100 ms) sem medida nova | Medida fora de alcance ou abaixo do mínimo (o sensor respondeu); ciclo sem medida nova dentro dos 100 ms (o sensor ainda está medindo) | `VigiaTof`, na navegação |
| MPU6050 | Leitura do giroscópio (o `AcompanhadorGiro` conta a falha) ou do acelerômetro não confirmada | Leitura que falhou porque a navegação estava com o barramento, reiniciando um ToF | `leituraDaImu`, na tarefa da IMU |

**Situações de cada dispositivo** (`SupervisorI2c`), com os valores de `ConfiguracaoFalhasI2c.h`:

| Situação | Quando | Motores | O que acontece |
|---|---|---|---|
| `ok` | Respondendo | Seguem | Nada |
| `tentando` | De 1 a 4 falhas seguidas | Seguem | A leitura é repetida no ciclo seguinte (10 ms); uma leitura boa volta a `ok` |
| `em_falha` | 5 falhas seguidas | Parados | O dispositivo é reiniciado: o ToF pelo XSHUT (`TofVl53l0x::reiniciarSensor`), a IMU por `ImuMpu6050::iniciar()`. Depois de cada reinício, ele tem de novo as 5 tentativas, e dois reinícios ficam a pelo menos 500 ms um do outro |
| `inoperante` | 3 reinícios seguidos sem voltar | Parados | Não é mais reiniciado |

Em `em_falha` ou `inoperante`, 3 leituras boas seguidas devolvem o dispositivo a `ok`, e os motores voltam quando os 4 estiverem bem. Um dispositivo que ficou em reset no último reinício (o driver não conseguiu configurá-lo) não é mais lido, então só volta com o robô reiniciado.

**Motores.** A `TravaFalhaI2c` usa a mesma `MotoresComTrava` do boot: travada, toda potência vira freio, e o estimador do deslocamento fica sabendo que o robô parou. Ela só solta a trava que ela mesma pôs, então um boot reprovado continua travando até reiniciar. A navegação aplica a trava a cada ciclo, inclusive pela falha da IMU, e antes de reiniciar um ToF, para o robô não seguir andando durante o reinício. Ela também tira a permissão do `CicloNavegacao` (`EntradaCiclo::liberado`) enquanto a falha durar: o ciclo cancela o movimento e espera, e, quando a falha passa, percebe de novo a partir de onde parou e segue a corrida. Sem isso, o movimento travado acabaria por tempo esgotado, como `Falha` do ciclo.

**Log e telemetria.** Cada mudança de situação, cada reinício e cada mudança da trava viram uma linha. No exemplo, o ToF frontal falha no meio de um avanço e volta no primeiro reinício: o ciclo de navegação espera (`aguardando_largada`) e retoma percebendo a célula de novo:

```json
{"status":"i2c","dispositivo":"tof_frontal","situacao":"tentando"}
{"status":"i2c","dispositivo":"tof_frontal","situacao":"em_falha"}
{"status":"motores_travados_i2c"}
{"status":"reinicio_i2c","dispositivo":"tof_frontal","sucesso":true}
{"status":"navegacao","estado":"aguardando_largada","falha":"nenhuma","celulas":2}
{"status":"i2c","dispositivo":"tof_frontal","situacao":"ok"}
{"status":"motores_liberados_i2c"}
{"status":"navegacao","estado":"percebendo","falha":"nenhuma","celulas":2}
```

A telemetria repete em todo pacote `i2c_falhas`, os dispositivos em falha agora separados por vírgula (`""` sem falha), e `i2c_reinicios`, os reinícios pedidos desde o boot.

**Limites conhecidos.**

- O reinício de um VL53L0X segura a navegação e o barramento por algumas dezenas de ms (2 × 10 ms de partida mais a calibração do `init()`). Nesse tempo a IMU perde leituras, que não contam como falha, e o ângulo de giro não soma; os motores já estão parados.
- Os ToF são reiniciados um por vez. Se dois caírem juntos para o endereço de fábrica (0x29), por exemplo numa queda de tensão, um reinício pode não bastar: eles ficam `inoperante`, com os motores parados, e o robô precisa ser reiniciado.
- Um ToF sem resposta é declarado em falha em cerca de 50 ms; um ToF que responde mas parou de medir, em cerca de 0,55 s (uma falha a cada 110 ms sem medida nova).
- Nas tentativas da IMU (até 50 ms), o giro não soma ao ângulo, como já acontecia antes (#378). Se a falha pegar o robô girando, o rumo pode ficar alguns graus errado.

**Valores provisórios.** As 5 tentativas, as 3 leituras para recuperar, os 3 reinícios e os 500 ms entre reinícios ficam em `lib/falhas/src/ConfiguracaoFalhasI2c.h` e não foram medidos. Na bancada, com as rodas no ar e o monitor serial aberto, solte e recoloque o conector de um VL53L0X ou do MPU6050 com o robô ligado e confira, no log, a sequência acima e a volta dos motores. Combine com a eletrônica como soltar o conector sem curto no barramento.

## Envio da telemetria ao Supabase

A telemetria vai ao Supabase pelas Edge Functions, por HTTPS, a cada 1 s e sem atrasar a navegação (#236), sem perder amostras quando o Wi-Fi cai e sem duplicá-las quando ele volta (#238). O robô nunca escreve direto nas tabelas: a chave `anon` só lê.

```mermaid
flowchart LR
    tel["tarefaTelemetria (1 s)<br/>coletarAmostra"] -->|"registrar(): nunca usa a rede"| buf["ControladorEnvio<br/>buffer de 600 amostras"]
    buf -->|"ciclo() a cada 100 ms"| rede["tarefaRede<br/>ReconexaoWifi + EnvioHttpSupabase"]
    rede -->|"POST /functions/v1/telemetria"| sb[("Supabase")]
```

| Peça | Onde | O que faz |
|---|---|---|
| `ControladorEnvio`, `BufferCircular`, `PoliticaReenvio` | `lib/comunicacao` | Guardam as amostras até o servidor confirmar, reenviam em ordem com espera crescente e classificam as respostas |
| `ContratoTelemetria` | `lib/comunicacao` | JSON do lote, da criação e do encerramento da corrida, e a leitura das respostas |
| `ReconexaoWifi` | `lib/comunicacao` | Conecta e reconecta o Wi-Fi com espera crescente (1 s até 30 s), sem travar a tarefa, e passa para a rede reserva quando a principal não conecta (#491) |
| `CredenciaisSupabase` | `lib/comunicacao` | Confere as credenciais e monta as URLs das funções |
| `EnvioHttpSupabase` | `lib/drivers_esp32` | `IEnvioTelemetria` real: `HTTPClient` com `WiFiClientSecure`, cabeçalhos `apikey`, `Authorization` e `x-device-token` |
| `RedeWifiEsp32`, `TravaSecaoCritica` | `lib/drivers_esp32` | O Wi-Fi do ESP32 e a `ITrava` real (seção crítica do FreeRTOS) |
| `tarefaRede` | `src/main.cpp` | Prioridade 1 e pilha de 10 KB (TLS): Wi-Fi, criação da corrida, um lote por ciclo e o encerramento |

**Fluxo de uma corrida.** Com o Wi-Fi conectado, a tarefa de rede cria a corrida (`POST /corridas`, labirinto 4×4 por enquanto) e só então a coleta começa a registrar amostras, numeradas na hora (`numero_sequencia` 1, 2, 3...). Na chegada ao objetivo, ou aos 10 minutos, a coleta registra a última amostra e pede o encerramento; o `POST /corridas/{id}/encerrar` só sai depois de o buffer esvaziar, com `status` `concluida` ou `nao_concluida`.

### Credenciais

O **Wi-Fi (principal e reserva) e a URL do Supabase** já vêm no firmware, em `include/credenciais_padrao.h` (versionado), então quem compila não precisa de arquivo nenhum para conectar, gravar pelo Wi-Fi e **enviar a telemetria**. O `DEVICE_TOKEN` e a chave do Supabase são **opcionais**: o robô só os envia se existirem. As Edge Functions publicadas com `--no-verify-jwt` e sem o segredo `DEVICE_TOKEN` aceitam o robô só com a URL (veja `src/backend/README.md`). Se o seu projeto ainda exige a chave `anon`/publishable ou o token, ponha-os em `include/credenciais.h` (ignorado pelo Git; modelo em `credenciais.exemplo.h`, que também troca a rede só no seu computador). A chave `sb_secret_`/`service_role` nunca entra em firmware nem em repositório.

| Campo | Onde fica |
|---|---|
| Wi-Fi principal e reserva (2,4 GHz) | `credenciais_padrao.h` (versionado); `credenciais.h` troca só no seu computador |
| `CREDENCIAL_SUPABASE_URL` | `credenciais_padrao.h` |
| `CREDENCIAL_SUPABASE_ANON` (opcional) | só `credenciais.h` |
| `CREDENCIAL_DEVICE_TOKEN` (opcional) | só `credenciais.h` |

**Certificado:** não existe nada para configurar. O robô fala HTTPS com o Supabase sem conferir o certificado do servidor (decisão do projeto, para não ter atrito; o tráfego continua cifrado). Sem a URL, o robô ainda conecta no Wi-Fi e aceita gravação pelo Wi-Fi (`envio_desligado`).

### Rede da demonstração e plano B (#491)

As redes institucionais não servem: o portal cativo pede login no navegador e o WPA2 corporativo pede usuário, e o ESP32 não faz nenhum dos dois. Por isso a telemetria usa o hotspot de um celular, com um segundo celular de reserva. O resultado dos testes (qual celular é a principal e o sinal medido na pista) fica em `docs/07-testes/integracao.md`.

**Como o robô escolhe a rede.** Começa pela principal. Uma tentativa que não conecta em 10 s passa para a reserva na hora; só depois de as duas falharem seguidas o robô espera 1 s, 2 s, 4 s... até 30 s e recomeça pela principal. Se a conexão cair, ele tenta primeiro a mesma rede e, se ela não voltar em 10 s, a outra. Conectado na reserva, ele fica nela, mesmo que a principal volte. Sem nenhuma rede, a corrida segue: as amostras ficam no buffer (600, 10 minutos) e vão todas, em ordem, quando a rede volta.

**Hotspot.** Precisa estar em 2,4 GHz: no iPhone, ative **Maximizar Compatibilidade** no Acesso Pessoal; no Android, escolha a banda de 2,4 GHz nas opções do ponto de acesso. Deixe o celular desbloqueado e na tomada ou com bateria cheia (alguns desligam o hotspot sem clientes ou com a tela bloqueada), com dados móveis ligados e longe de outros hotspots na mesma sala.

**Roteiro de troca de rede no dia (menos de 5 minutos).**

1. Ligue o hotspot do celular que vai entrar, em 2,4 GHz, e confira nele o nome e a senha.
2. No computador da bancada, abra `src/firmware/include/credenciais.h` e troque `CREDENCIAL_WIFI_SSID` e `CREDENCIAL_WIFI_SENHA` (ou os campos da reserva). Não mexa nos outros campos.
3. Conecte o robô pela USB e grave: `pio run -e esp32_devkit -t upload` (cerca de 1 minuto).
4. Abra o monitor (`pio device monitor -e esp32_devkit`) e espere `{"status":"wifi_conectado","rede":"principal",...}` com `rssi` acima de -75; depois, `corrida_criada`.
5. Se não conectar em 30 s: confira os 2,4 GHz e a senha no celular e repita o passo 3. Para diagnosticar sem o robô, grave a bancada (`pio run -e bancada_geral_devkit -t upload`), tecle `w` e depois `v`: a varredura mostra o nome exato de cada rede visível (o SSID diferencia maiúsculas) e se a principal e a reserva aparecem. Na bancada, `p` conecta numa rede visível sem regravar; no robô, a rede vem só do `credenciais.h`.

Se a principal cair durante a corrida, não é preciso fazer nada: o robô passa para a reserva sozinho, e o que ficou no buffer vai junto.

### Operação remota: painel, telnet e bateria

Com a chave geral ligando toda a energia do robô, não há cabo USB na pista. O robô se conecta ao Wi-Fi, abre um **telnet na porta 23** (`ConsoleRemoto`) e o computador o acompanha e ativa à distância, enquanto a tarefa de rede continua enviando a telemetria ao banco. O IP sai no log (`wifi_conectado`, com `ip` e `telnet`) e no comando `E`.

```bash
nc IP_DO_ROBO 23
```

Os comandos são de uma letra, os mesmos na serial e no telnet (no `nc`, depois de cada letra, Enter):

| Comando | O que faz |
|---|---|
| `L` | Libera a largada sem o gesto; vale quando o robô estiver pronto (boot aprovado e giroscópio calibrado), por até 30 s (`LARGADA_PENDENTE_MAXIMA_MS`): depois o pedido expira (`largada_expirada`) |
| `X` | **Parada de emergência:** freia na hora, tira a largada e volta a esperar. Larga de novo pelo painel, com `L` ou o gesto |
| `Z` | Para o robô recolocado na partida à mão: zera a estimativa, volta ao centro da célula e a aguardar a largada |
| `B` | Repete o relatório do boot |
| `E` | Estado em uma linha: fase, etapa do ciclo, largada liberada, bateria (mV e %), Wi-Fi, IP, telnet e linhas de log descartadas |

Como funciona sem atrapalhar a navegação:

- **O robô nunca espera a rede para escrever o log.** `println` e `printf` do `ConsoleRemoto` mandam o texto para a serial e para uma fila de 2 KB na memória. Só a **tarefa do console** (prioridade 1, a cada 20 ms) fala com o cliente telnet. Se o Wi-Fi ou o cliente travarem, a fila enche e o texto novo é descartado (e contado em `console_descartados`), mas a navegação (prioridade 2, a cada 10 ms) segue sem esperar.
- **Comandos agem em até cerca de 20 ms**, na tarefa do console, e não esperam o ciclo de 1 s da telemetria nem a chamada HTTPS da tarefa de rede (que pode esperar o servidor por até 5 s).
- **Um cliente por vez**; um novo derruba o anterior. A fila só recebe texto com um cliente conectado. O telnet não tem senha: use só na rede do laboratório.
- **Wi-Fi sem economia de energia** (`WiFi.setSleep(false)`), para o telnet e o envio terem menos latência e perdas.

**Bateria.** O `BateriaAdc` lê o GPIO34 (ADC1, que funciona com o Wi-Fi ligado) pelo divisor de 100 kΩ / 33 kΩ, média de 16 leituras a cada ciclo da telemetria. A tensão vai em `tensao_bateria` da telemetria serial e do banco (em mV nas amostras; `0` sem medida, que o banco ignora). Abaixo de 6,6 V, o log traz `{"status":"bateria","situacao":"fraca","mv":...}`, e volta a `ok` só acima de 6,8 V (histerese de 200 mV, para a queda dos motores não fazer o aviso piscar). Com o robô só na USB (chave geral desligada), a leitura é 0 (`sem_medida`). O robô **não** trava os motores por bateria fraca: o aviso é para recarregar.

**Sem botão de largada.** A chave geral liga a energia direto da bateria, e o robô não tem o BTN_START (o GPIO23 ficou livre). Veja também a [largada em qualquer célula](#largada-em-qualquer-célula): o robô pode ser posto em qualquer célula, e o painel mostra o labirinto que ele descobriu. Depois de ligado, ele faz o boot, calibra e espera a largada, que vem do **painel**, do telnet (`L`) ou do gesto da mão.

#### Painel: largar, parar e ver os logs (Supabase)

O painel web ([`src/frontend`](../frontend/README.md)) tem o bloco "Controle e logs do robô", com os botões **INICIAR**, **PARAR** e **ZERAR** e os logs do robô ao vivo. Não precisa de telnet nem do computador na mesma rede do robô: o robô só precisa de Wi-Fi com internet.

```text
painel --POST /robo/comandos (x-painel-token)--> Supabase <--POST /robo/comandos/proximo (x-device-token)-- robô
painel <--Realtime (logs_robo, comandos_robo)-- Supabase <--POST /robo/logs (x-device-token)----------------- robô
```

- **Comandos.** A tarefa de rede busca o próximo comando a cada 1,5 s (`PERIODO_CONSULTA_COMANDO_MS`), na mesma conexão HTTPS da telemetria. `iniciar` faz o mesmo que o `L`, `parar` o que o `X` e `zerar` o que o `Z`. O atraso típico entre o clique e o robô agir é de 1,5 s, mais a chamada. O comando é entregue **uma vez só** e **vale 30 s** no servidor: um `iniciar` esquecido não larga o robô minutos depois. Um `parar` cancela o `iniciar` pendente e passa na frente dos outros.
- **Logs.** As linhas de evento `{"status":"..."}` (largada, colisão, falha do I²C, bateria fraca, parada, calibração...) vão para uma fila de 24 linhas e a tarefa de rede as envia ao banco a cada 2 s, em lotes de até 10 (`PERIODO_ENVIO_LOGS_MS`). Os contadores `envio` (a cada 10 s) e a telemetria de 1 s não entram. É de melhor esforço: se o envio falha, as linhas se perdem, e o comando `E` mostra `logs_painel_perdidos` e `logs_painel_descartados` (fila cheia). Os logs com mais de 7 dias são apagados.
- **Segurança.** Os comandos exigem a senha do painel (`x-painel-token`, o segredo `PAINEL_TOKEN` no Supabase), que é outra credencial que o `DEVICE_TOKEN` do robô: o token de um não vale na rota do outro. O painel só **lê** as tabelas (RLS). Veja a [função `robo`](../backend/README.md#edge-function-robo-comandos-do-painel-e-logs-do-robô).
- **Parar sempre vale.** O `PARAR` do painel leva até 1,5 s mais a chamada HTTPS (até 5 s no pior caso, com a rede lenta). Para parar na hora, use o telnet (`X`, cerca de 20 ms) ou a chave geral. O painel não substitui a chave geral como parada de emergência.

#### Pelo terminal (`scripts/robo.py`)

O mesmo canal do painel, sem abrir o navegador, para testes e scripts. Só usa a biblioteca padrão do Python (sem `pip install`), a partir de `src/firmware`:

```bash
export SUPABASE_URL=https://xxxx.supabase.co SUPABASE_ANON_KEY=... PAINEL_TOKEN=...   # ou --env ../backend/.env
./scripts/robo.py iniciar --esperar   # larga o robô e diz em quantos segundos ele buscou o comando
./scripts/robo.py parar               # freia e volta a esperar a largada
./scripts/robo.py zerar               # robô recolocado na partida
./scripts/robo.py logs --seguir       # acompanha os logs ao vivo (Ctrl+C sai); `logs -n 50` mostra os últimos 50
./scripts/robo.py estado              # último comando (entregue ou não) e os últimos logs
```

Os comandos usam a senha `PAINEL_TOKEN` (a mesma do painel); ler os logs só precisa da chave `anon`, como o painel. O código de saída é 0 se deu certo e 1 se falhou (senha errada, função não publicada, robô que não buscou o comando em 30 s com `--esperar`), então serve em scripts de teste, por exemplo `./scripts/robo.py iniciar --esperar && sleep 20 && ./scripts/robo.py parar`. O `--esperar` conta o tempo até o robô **buscar** o comando, não até ele andar: os logs (`largada_liberada`) mostram quando ele largou. Tem testes em `scripts/testes/test_robo.py`, sem rede nem Supabase.

Estas partes foram testadas no computador (fila, filtro do telnet, bateria, contrato do painel) e na bancada geral (`o` e `k` no submenu de telemetria). O teste no robô, com a pista, é: publicar a função `robo`, ligar a chave, esperar `wifi_conectado`, ver os logs no painel, clicar INICIAR e, com o robô andando, PARAR (e, em paralelo, `E` e `X` pelo telnet).

### Log

| Mensagem | Quando |
|---|---|
| `wifi_redes` (com a `quantidade`) | Na partida da tarefa de rede: 1 (só a principal) ou 2 (com a reserva) |
| `wifi_conectado` (com a `rede`, o `rssi`, o `ip` e a porta do `telnet`) | O Wi-Fi conectou, na `principal` ou na `reserva` |
| `bateria` (com a `situacao` e os `mv`) | A bateria ficou `fraca` (abaixo de 6,6 V), voltou a `ok` ou ficou `sem_medida` (chave geral desligada) |
| `largada_pedida`, `largada_liberada`, `largada_expirada`, `parada_remota`, `estado` | Os comandos `L`, `X` e `E`, a largada liberada (pelo gesto, pelo painel ou pelo `L`) e o pedido de largada que expirou (o robô não ficou pronto em 30 s) |
| `comando_do_painel` (com o `comando`) | A tarefa de rede buscou um comando do painel e o executou |
| `wifi_caiu` (com a `rede`) | A conexão caiu; o robô tenta de novo a mesma rede e depois a outra |
| `corrida_criada` (com o `corrida_id`) | O servidor criou a corrida; a coleta começa |
| `falha_criar_corrida` (com o `codigo`) | Não criou; tenta de novo em 1 s, 2 s, 4 s... até 30 s |
| `envio` (a cada 10 s) | Contadores: `ocupacao` do buffer, `perdidas` por buffer cheio, `confirmadas`, `existentes` (reenvios que o servidor já tinha), `descartadas`, `tentativas`, `falhas`, `reenvios`, `wifi_quedas`, `wifi_rede` (`principal` ou `reserva`), `wifi_trocas` (passagens de uma rede para a outra), `rssi` (0 sem conexão) e `pausado` |
| `envio_pausado` | O servidor respondeu `401`/`403` (a chave ou o token estão errados) ou um código que não se resolve sozinho, como um `3xx` de URL errada; o envio para. O `motivo` sai como `credenciais_recusadas` nos dois casos |
| `corrida_encerrada` | O servidor confirmou o encerramento |

### Valores provisórios e memória

| Parâmetro | Arquivo | Valor |
|---|---|---|
| Capacidade do buffer | `ConfiguracaoReenvio.h` | 600 amostras (10 min a 1/s), 24 bytes cada: cerca de 14 KB |
| Maior lote | `ConfiguracaoReenvio.h` | 100 amostras (o limite do servidor) |
| Espera entre tentativas de envio | `ConfiguracaoReenvio.h` | 1 s, dobrando até 30 s, e fica nos 30 s enquanto a rede não volta; volta a 1 s depois de um sucesso, de um lote descartado ou do `retomar()` |
| Tempo limite do encerramento | `ConfiguracaoReenvio.h` | 10 s (depois disso o robô pode seguir; o envio continua tentando) |
| Tempo limite de uma chamada HTTPS | `ConfiguracaoRede.h` | 5 s |
| Ciclo da tarefa de rede | `ConfiguracaoRede.h` | 100 ms (um lote por ciclo, no máximo) |
| Tempo para o Wi-Fi conectar e esperas entre tentativas | `ConfiguracaoRede.h` | 10 s por rede; com a reserva, a espera (1 s dobrando até 30 s) só entra depois de as duas falharem |
| Espaço do JSON do lote | `ConfiguracaoRede.h` | 280 bytes por amostra, cerca de 28 KB reservados no cliente HTTP |

O envio ocupa cerca de 45 KB de RAM fixa (buffer, cópia do lote e JSON), de cerca de 320 KB de RAM de dados do ESP32.

**Ainda falta, fora deste firmware:** a Edge Function `telemetria` (#229), que recebe o lote e responde `{"gravadas": n, "existentes": m}`. Enquanto ela não existir, o servidor responde `404` e o `ControladorEnvio` descarta os lotes (contados em `descartadas`). A velocidade vai zerada até o cálculo da velocidade instantânea entrar na telemetria, e a tensão e a corrente vão zeradas porque a Rev 2.0 não mede a bateria.

## Aguardando Largada (`lib/navegacao`, #242)

Depois de calibrar, o robô avisa que está pronto: envia amostras com `estado_corrida = aguardando`, na célula de partida, com tempo e velocidade zerados, e o dashboard mostra o Frame 01_Idle (robô na partida e cards zerados) até ele largar. A `FaseCorrida` decide, a cada ciclo da telemetria, o que registrar.

```
AguardandoCalibracao --calibração bem-sucedida--> AguardandoLargada --largou--> EmCorrida --objetivo ou 10 min--> Encerrada
```

| Fase | O que o robô faz | Telemetria |
|---|---|---|
| `aguardando_calibracao` | Calibrando (boot) | Nada. A corrida nem é criada no servidor |
| `aguardando_largada` | Parado na partida | `aguardando`, tempo 0, velocidade 0: a primeira logo ao entrar e uma a cada `PERIODO_AMOSTRA_AGUARDANDO_MS` (5 s). Uma espera de 5 min gera 60 amostras, e não 300 |
| `em_corrida` | Largou: deslocamento ≥ `DESLOCAMENTO_MINIMO_LARGADA_MM` (20 mm) | `explorando`, uma por ciclo; o cronômetro dos 10 min começa na largada |
| `encerrada` | Objetivo alcançado ou 10 min | Última amostra `parado`, e o encerramento da corrida |

**Quando o robô passa a aguardar.** (1) A `RotinaCalibracao` do boot termina com `Sucesso` (log `{"status":"aguardando_largada"}`). (2) Se ela falha mas o autoteste foi aprovado e o giroscópio calibra sozinho (tarefa da IMU), o robô também passa a aguardar (`"calibracao":"giroscopio"` no log). Sem calibração, nenhuma corrida é criada.

**A corrida é criada depois da calibração**, e não ao ligar o Wi-Fi como antes: assim o dashboard só vê uma corrida `em_andamento` com o robô pronto. O tempo de espera não gasta os 10 minutos.

**Largada.** O log mostra `{"status":"largada"}`. O comando serial `Z` (robô recolocado na partida à mão) volta a `aguardando_largada`; uma corrida encerrada continua encerrada. A telemetria serial traz o campo `fase`.

**Dashboard.** Uma corrida `em_andamento` sem leitura de depois da largada aparece como "AGUARDANDO LARGADA DO ROBÔ". As leituras `aguardando` mostram o robô na célula de partida, mas não contam para o gráfico, a velocidade média nem o cronômetro; a primeira leitura `explorando` passa a tela para "CORRIDA EM ANDAMENTO".

Valores **provisórios** em `ConfiguracaoLargada.h`: o deslocamento mínimo (acima da oscilação da estimativa parado e abaixo de meia célula) e o período da amostra de espera. Confira na bancada com o robô parado e depois empurrado.

**Validação do limiar de 20 mm na bancada.** Hoje, sem encoder, o deslocamento vem da potência comandada aos motores, então mexer o robô à mão (alinhar contra as paredes da partida) não soma deslocamento e não dispara a largada. Com os encoders instalados isso muda: o deslocamento passa a ser medido nas rodas. Nesse caso, posicione o robô encostando nas paredes da célula de partida, confira que nenhum `{"status":"largada"}` sai no log e, se sair, aumente `DESLOCAMENTO_MINIMO_LARGADA_MM` (sem passar de meia célula, 90 mm).

**Nova tentativa.** Depois do objetivo ou dos 10 minutos a corrida está encerrada no servidor. O comando `Z` zera a odometria, mas **não** começa outra tentativa: o log mostra `{"status":"aviso","motivo":"corrida_encerrada_reinicie_a_placa_para_nova_tentativa"}`, e é preciso reiniciar a placa (cada tentativa é uma corrida nova).

Testes: `pio test -e native -f test_fase_corrida` (fases, limiares, volta do `millis()` e o caminho até o servidor simulado, com o JSON do lote).

## Instalação

Instale o PlatformIO por uma das opções:

- Extensão **PlatformIO IDE** no VS Code (abra a pasta `src/firmware`).
- Linha de comando: `pip install platformio`.

## Compilar, gravar e testar

Execute os comandos dentro de `src/firmware`:

| Objetivo | Comando |
|---|---|
| Compilar para a placa (ESP32 DevKit V1) | `pio run -e esp32_devkit` |
| Gravar na placa | `pio run -e esp32_devkit -t upload` |
| Gravar a bancada geral (menu de sensores, motores e telemetria) | `pio run -e bancada_geral_devkit -t upload && pio device monitor -e bancada_geral_devkit` |
| Gravar o firmware de bancada dos VL53L0X | `pio run -e bancada_tof_devkit -t upload` (ou pelo `scripts/bancada_tof.py`) |
| Gravar o firmware de bancada do deslocamento | `pio run -e bancada_deslocamento_devkit -t upload` (ou pelo `scripts/bancada_deslocamento.py`) |
| Abrir o monitor serial | `pio device monitor` (`B` repete o relatório do boot; `Z` zera os encoders) |
| Largada fixa em (0, 0) em vez de qualquer célula | troque `-DMICROMOUSE_LARGADA_EM_QUALQUER_CELULA=1` por `=0` no `platformio.ini` |
| Rodar os testes no computador | `pio test -e native` |
| Rodar um teste específico | `pio test -e native -f test_nucleo` |

## Pinagem e log serial

A placa é o **ESP32 DevKit V1** (ESP32 clássico), com a pinagem da tabela de fiação da bancada integrada. A ESP32-C3 Super Mini do esquemático Rev 2.0 saiu do projeto. Os números estão em `lib/nucleo/src/Pinos.h`, conferidos pelo `test_pinos` e por `static_assert` na compilação (GPIO repetido ou que não existe no DevKit reprova o build):

| Função | GPIO |
|---|---|
| I²C: SDA / SCL (3 VL53L0X e MPU6050) | 21 / 22 |
| XSHUT dos VL53L0X: esquerdo / frontal / direito | 16 / 17 / 4 |
| Motor esquerdo no DRV8833: IN1 / IN2 | 25 / 26 |
| Motor direito no DRV8833: IN3 / IN4 | 27 / 14 |
| Encoder esquerdo: A / B | 32 / 33 |
| Encoder direito: A / B | 18 / 19 |
| Bateria (ADC1, divisor 100 kΩ / 33 kΩ) | 34 |

O **log serial sai pela UART0** (GPIO1/GPIO3), pelo conversor USB da placa (CP210x ou CH340): a porta aparece como `/dev/ttyUSB0` no Linux, `/dev/cu.usbserial-*` ou `/dev/cu.wchusbserial-*` no macOS e `COMx` no Windows. Abrir o monitor reinicia a placa. Sem computador conectado, a UART transmite do mesmo jeito e o log se perde, sem atrasar o firmware. GPIO6 a GPIO11 (flash) e GPIO1/GPIO3 (UART0) ficam livres de periféricos.

## IMU (MPU6050) e barramento I²C

O giroscópio do MPU6050 dá o **ângulo de giro** (yaw) do robô, a principal fonte de orientação enquanto não há encoders. A lógica (`lib/imu`) é testada no computador com o `ImuSimulado`; o driver (`ImuMpu6050`, em `drivers_esp32`) só lê os registradores.

| Peça | Onde | O que faz |
|---|---|---|
| `IImu` | `lib/hal` | `lerTaxaGiroZ(taxa)`: taxa de giro em décimos de °/s, positiva para a esquerda |
| `ImuMpu6050` | `lib/drivers_esp32` | Reinicia o sensor, confere o `WHO_AM_I`, liga o filtro de 42 Hz, configura a faixa e lê os dois bytes do eixo Z (registradores 0x47 e 0x48) |
| `BarramentoI2c` | `lib/drivers_esp32` | O `Wire` com um mutex do FreeRTOS: toda transação I²C passa por `BarramentoI2c::Uso` |
| `IAcelerometro` | `lib/hal` | `lerAceleracaoPlano(ax, ay)`: aceleração no plano do chão, em mg (detecção de colisão, #192). O `ImuMpu6050` também a implementa, lendo os registradores 0x3B a 0x3E |
| `AcompanhadorGiro` | `lib/imu` | Um ciclo da tarefa da IMU: calibra o viés na largada (recomeça sozinha se o robô se mexer), integra o ângulo e invalida o ângulo depois de 5 falhas seguidas |
| `tarefaImu` | `src/main.cpp` | Lê a IMU a cada 10 ms com `vTaskDelayUntil` (intervalo fixo), com prioridade 3, e publica a `LeituraGiro`, que as outras tarefas leem por `lerGiro()`. Cada leitura passa pelo supervisor do I²C, que reinicia a IMU depois de 5 falhas seguidas (#241) |
| `tarefaImu` | `src/main.cpp` | Lê a IMU a cada 10 ms com `vTaskDelayUntil` (intervalo fixo), com prioridade 3, e publica a `LeituraGiro`, que as outras tarefas leem por `lerGiro()`, e a aceleração no plano, que a navegação lê por `lerAceleracao()` |

**Barramento compartilhado.** Os 3 VL53L0X (lidos pela navegação) e o MPU6050 (lido pela tarefa da IMU) usam o mesmo SDA/SCL. Uma transação no meio de outra mistura os bytes dos dois sensores, então **todo acesso ao `Wire` precisa estar dentro de um `BarramentoI2c::Uso`**, inclusive o do driver dos ToF. A proteção é um mutex, e não uma seção crítica (`portENTER_CRITICAL`): a seção crítica desliga as interrupções, de que o driver I²C depende. Se o barramento não vier em `ESPERA_MAXIMA_I2C_MS` (8 ms), a leitura falha e é contada, em vez de atrasar a tarefa.

```cpp
micromouse::BarramentoI2c::Uso uso(barramentoI2c);
if (uso.conseguiu()) {
  valida = tof.lerDistanciasLaterais(distancias);   // o barramento fica livre ao sair do bloco
}
```

**Na largada.** A calibração do boot (`lib/calibracao`, 50 leituras em 0,5 s) dá o viés; se ela falhar, nos primeiros 2 s (200 leituras) a tarefa da IMU calibra sozinha. Em ambos os casos o robô precisa ficar parado: a média vira o viés. A mensagem `{"status":"giroscopio_calibrado"}` sai no log quando a calibração termina. Ao iniciar, o log mostra `imu_iniciada` com o `who_am_i` (0x68 no MPU6050) ou `falha_imu` se o sensor não respondeu.

**Valores provisórios**, para conferir na bancada:

| Parâmetro | Arquivo | Valor |
|---|---|---|
| Faixa do giroscópio | `ConfiguracaoImu.h` | ±500 °/s |
| Faixa do acelerômetro | `ConfiguracaoImu.h` | ±4 g |
| Período de leitura | `ConfiguracaoImu.h` | 10 ms (100 leituras por segundo, igual à taxa configurada no sensor) |
| Amostras da calibração, variação máxima e zona morta | `ConfiguracaoImu.h` | 200, 5 °/s e 0,3 °/s |
| Sensor de cabeça para baixo | `ConfiguracaoImu.h` (`INVERTER_GIRO_Z`) | `false`: girando o robô para a esquerda com a mão, a taxa tem que ser positiva |
| Falhas seguidas que invalidam o ângulo | `ConfiguracaoImu.h` | 5 (50 ms) |
| Frequência do I²C e espera pelo barramento | `Configuracao.h` | 100 kHz e 8 ms |

## Padrão de testes

| Nível | Onde roda | Ferramenta | Quando usar |
|---|---|---|---|
| Unitário | Computador (`native`) | Unity | Lógica pura: tipos, classificação, mapa, serialização |
| Integração | Computador (`native`) | Unity, com falsos de `simulacao` no lugar do hardware | Percepção → mapa em labirinto simulado; ToF → mapa pelas amostras brutas (`test_integracao_tof`) |
| Bancada | Placa com o hardware real | Monitor serial, checklist do teste e os scripts de `scripts/` (testados em `scripts/testes/`, sem a placa) | Sensores VL53L0X (`bancada_tof.py`), deslocamento sem encoder (`bancada_deslocamento.py`), encoders, motores |

Para criar um teste:

1. Crie a pasta `test/test_<modulo>/` (o prefixo `test_` é obrigatório).
2. Adicione um arquivo `.cpp` com `setUp`, `tearDown`, as funções `test_*` e um `main` com `RUN_TEST`. Use `test/test_nucleo/test_direcao.cpp` como modelo.
3. Rode `pio test -e native -f test_<modulo>`.

Nomeie as funções de teste pelo comportamento esperado (`test_classifica_como_parede_quando_distancia_abaixo_do_limiar`) e mantenha cada teste verificando uma única regra.

## Convenções

**Idioma do código:** nomes de pastas, arquivos, tipos, funções, variáveis, constantes e testes em português, sem acentos (identificadores só com ASCII), e comentários em português. Mantêm-se em inglês apenas as APIs e os termos consagrados: `setup`/`loop`, `Serial`, `xTaskCreate`, `LiDAR`, `UART`, `PWM`, `buffer`, `ISensorDistancia` (prefixo `I` de interface).

| Elemento | Estilo | Exemplo |
|---|---|---|
| Tipos e enums | `PascalCase` | `Direcao`, `EstadoParede` |
| Valores de enum | `PascalCase` | `Direcao::Norte` |
| Funções e variáveis | `camelCase` | `girarDireita`, `frenteMm` |
| Constantes | `MAIÚSCULAS_COM_SUBLINHADO`, sem acento | `MAX_LINHAS_LABIRINTO` |
| Unidade no nome | sufixo | `distanciaMm`, `periodoMs` |
| Testes | `test_<comportamento>` | `test_oposta_inverte_a_direcao` |

**Estrutura:**

- Código dentro do namespace `micromouse`.
- Um arquivo `.h` por tipo ou conceito, com `#pragma once`.
- Cada tarefa do épico adiciona seus arquivos na pasta da própria camada e seus testes em `test/test_<modulo>/`.
- A pinagem está em `lib/nucleo/src/Pinos.h` e segue o esquemático Rev 2.0 (ver [hardware](../../docs/04-projeto-conceitual/hardware.md)). Ela é o único lugar com número de GPIO; o teste `test_pinos` reprova repetição e GPIO inexistente.

## CI

Todo PR para a `main` (e todo push nela) roda o workflow **CI Firmware** (`.github/workflows/ci-firmware.yml`). A `main` é protegida: o PR só pode ser integrado com os dois checks verdes.

| Check | O que faz | Reprova quando |
|---|---|---|
| **Testes nativos** | Roda `pio test -e native_cobertura` (os testes do `native` com medição de cobertura) e gera o relatório com o `gcovr` | Algum teste falha ou a cobertura das linhas de `lib/` fica abaixo de 80% |
| **Build ESP32-C3** (nome mantido por causa da proteção da `main`; o job compila o ESP32 DevKit V1) | Roda `pio run` no robô (`esp32_devkit`) e nas bancadas (`bancada_tof_devkit`, `bancada_geral_devkit` e `bancada_deslocamento_devkit`) | Algum firmware não compila para a placa |

A cobertura mede só o código compilado nos testes nativos (`lib/`, sem `drivers_esp32`); `src/main.cpp` fica de fora. Código novo em `lib/` sem teste derruba a cobertura e reprova o PR.

### Como ler o resultado

1. No PR, abra a aba **Checks** e escolha **CI Firmware**.
2. Clique no job com ✗ e expanda o passo que falhou:
   - **Rodar os testes com cobertura:** procure a linha `FAIL`. Ela mostra o arquivo, a linha e a mensagem do Unity, por exemplo `Expected 2 Was 1`.
   - **Exigir cobertura mínima de 80%:** a cobertura ficou abaixo da meta. Veja na tabela do resumo quais arquivos têm linhas sem teste.
   - **`pio run -e esp32_devkit`** (ou de uma bancada): erro de compilação. A mensagem do compilador indica o arquivo e a linha.
3. A tabela de cobertura aparece no **Summary** do workflow. O relatório HTML linha a linha fica no artefato **cobertura-firmware** (no fim da página do Summary, disponível por 14 dias): baixe, descompacte e abra o `index.html`.

### Rodar localmente antes de abrir o PR

Dentro de `src/firmware`:

| Objetivo | Comando |
|---|---|
| Mesmos testes do CI, com cobertura | `pio test -e native_cobertura` |
| Ver a cobertura (precisa de `pip install gcovr`) | `gcovr --root . --filter 'lib/' --object-directory .pio/build/native_cobertura --txt` |
| Conferir a meta de 80% | `gcovr --root . --filter 'lib/' --object-directory .pio/build/native_cobertura --fail-under-line 80` |
| Mesmo build do CI | `pio run -e esp32_devkit` (e os três `bancada_*_devkit`) |

O resultado esperado hoje é **10 testes aprovados** e cobertura de 100%. A pasta `cobertura/` é ignorada pelo Git.
