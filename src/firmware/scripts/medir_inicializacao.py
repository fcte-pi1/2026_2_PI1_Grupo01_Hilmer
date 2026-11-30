#!/usr/bin/env python3
"""Tempos de inicialização do robô a partir do log do boot (#526, RNF08 e RNF09).

O firmware já mede os dois tempos e os imprime a cada boot, na serial e no telnet:

- `{"tipo":"boot",...,"boot_ms":412,...}`: do início do programa até o fim do autoteste do I²C;
- `{"status":"calibracao","estado":"sucesso","duracao_ms":157,...}`: a autocalibração dos ToF e do
  giroscópio (RNF08, meta de 1000 ms).

O robô fica pronto para a largada logo depois da calibração (`{"status":"aguardando_largada"}`). O tempo
até "pronto" é estimado como `boot_ms + duracao_ms` da calibração (RNF09, meta de 2000 ms). Ele deixa de
fora só a iniciação da IMU, entre os dois, e por isso é um limite inferior: o script avisa disso. Se a
linha do `aguardando_largada` trouxer um `pronto_ms`, ele é usado no lugar da estimativa.

Procedimento (robô **só na bateria**: nunca ligue o USB com a bateria ligada, risco 2 da eletrônica):

1. Robô na célula de partida, no Wi-Fi do laboratório, com o painel aberto.
2. Ligar a chave geral, esperar "Calibrado: aguardando a largada" nos logs do painel, desligar, esperar
   5 s e ligar de novo, até completar 10 boots.
3. Baixar os logs do banco e gerar a tabela:

    ./scripts/robo.py logs -n 200 > log_boot.txt
    python3 scripts/medir_inicializacao.py log_boot.txt --minimo 10

Só as linhas `{"status":...}` vão ao painel: a autocalibração (RNF08) chega, mas o relatório do boot
(`boot_ms`) não. Sem ele, o tempo até "pronto" (RNF09) sai como "—", a menos que o firmware mande o
`pronto_ms` na linha do `aguardando_largada`. O log da serial ou do telnet, quando houver, traz os dois.

Código de saída: 0 com todos os boots dentro das metas; 1 se algum passou da meta, se algum boot não
calibrou ou se há menos boots que `--minimo`.
"""

import argparse
import json
import statistics
import sys

META_CALIBRACAO_MS = 1000  # RNF08
META_PRONTO_MS = 2000  # RNF09


def objetos_json(linhas):
    """Os objetos JSON das linhas do log (o resto da linha, como o horário do telnet, é ignorado)."""
    for linha in linhas:
        inicio = linha.find("{")
        if inicio < 0:
            continue
        try:
            objeto = json.loads(linha[inicio:].strip())
        except json.JSONDecodeError:
            continue
        if isinstance(objeto, dict):
            yield objeto


def boots(linhas):
    """Um dicionário por boot: `boot_ms`, `calibracao_ms`, `estado_calibracao` e `pronto_ms` (medido ou None)."""
    lista = []
    for obj in objetos_json(linhas):
        if obj.get("tipo") == "boot":
            lista.append({"boot_ms": obj.get("boot_ms"), "calibracao_ms": None, "estado_calibracao": None,
                          "pronto_ms": None})
        elif obj.get("status") == "calibracao" and (not lista or lista[-1]["calibracao_ms"] is not None):
            # Log do painel: não tem o relatório do boot, e cada linha da calibração é um boot novo.
            lista.append({"boot_ms": None, "calibracao_ms": obj.get("duracao_ms"),
                          "estado_calibracao": obj.get("estado"), "pronto_ms": None})
        elif not lista:
            continue  # linhas de antes do primeiro boot do arquivo
        elif obj.get("status") == "calibracao":
            lista[-1]["calibracao_ms"] = obj.get("duracao_ms")
            lista[-1]["estado_calibracao"] = obj.get("estado")
        elif obj.get("status") == "aguardando_largada" and "pronto_ms" in obj:
            lista[-1]["pronto_ms"] = obj["pronto_ms"]
    return lista


def tempo_pronto(boot):
    """Tempo até "pronto para a largada", em ms, e se ele é estimado."""
    if boot["pronto_ms"] is not None:
        return boot["pronto_ms"], False
    if boot["boot_ms"] is None or boot["calibracao_ms"] is None:
        return None, True
    return boot["boot_ms"] + boot["calibracao_ms"], True


def resumo(valores):
    return (statistics.mean(valores), max(valores)) if valores else (None, None)


def relatorio(lista):
    """Tabela em Markdown e se todos os boots cumpriram as metas."""
    linhas = ["| Boot | Boot até o autoteste (ms) | Autocalibração (ms) | Pronto para a largada (ms) | Calibração |",
              "|:---:|---:|---:|---:|---|"]
    calibracoes, prontos, estimado, ok = [], [], False, True
    for i, b in enumerate(lista, start=1):
        pronto, foi_estimado = tempo_pronto(b)
        estimado = estimado or (foi_estimado and pronto is not None)
        if b["calibracao_ms"] is not None:
            calibracoes.append(b["calibracao_ms"])
        if pronto is not None:
            prontos.append(pronto)
        if b["estado_calibracao"] != "sucesso":
            ok = False
        if (b["calibracao_ms"] or 0) > META_CALIBRACAO_MS or (pronto or 0) > META_PRONTO_MS:
            ok = False
        fmt = lambda v: "—" if v is None else str(v)
        linhas.append(f"| {i} | {fmt(b['boot_ms'])} | {fmt(b['calibracao_ms'])} | {fmt(pronto)} | "
                      f"{b['estado_calibracao'] or 'não calibrou'} |")
    media_c, max_c = resumo(calibracoes)
    media_p, max_p = resumo(prontos)
    fmt1 = lambda v: "—" if v is None else f"{v:.0f}"
    linhas += ["", "| Medida | Média (ms) | Máximo (ms) | Meta (ms) | Dentro da meta |", "|---|---:|---:|---:|:---:|",
               f"| Autocalibração (RNF08) | {fmt1(media_c)} | {fmt1(max_c)} | {META_CALIBRACAO_MS} | "
               f"{'—' if max_c is None else ('sim' if max_c <= META_CALIBRACAO_MS else 'não')} |",
               f"| Pronto para a largada (RNF09) | {fmt1(media_p)} | {fmt1(max_p)} | {META_PRONTO_MS} | "
               f"{'—' if max_p is None else ('sim' if max_p <= META_PRONTO_MS else 'não')} |"]
    if estimado:
        linhas += ["", "O tempo até \"pronto\" é a soma `boot_ms` + autocalibração: deixa de fora a iniciação da IMU "
                       "entre os dois, então é um limite inferior."]
    return "\n".join(linhas), ok and bool(lista)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("log", help="arquivo com o log da serial ou do telnet")
    ap.add_argument("--minimo", type=int, default=0, help="quantos boots o log precisa ter (o #526 pede 10)")
    args = ap.parse_args(argv)
    with open(args.log, encoding="utf-8", errors="replace") as f:
        lista = boots(f)
    texto, ok = relatorio(lista)
    print(f"{len(lista)} boot(s) no log.\n")
    print(texto)
    if len(lista) < args.minimo:
        print(f"\nFaltam boots: o log tem {len(lista)}, o mínimo é {args.minimo}.")
        ok = False
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
