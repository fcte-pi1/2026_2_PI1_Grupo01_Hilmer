"""Testes do `scripts/medir_inicializacao.py` (#526) com logs de boot montados no teste.

Os logs abaixo são simulados: seguem o formato que o firmware imprime (relatório do boot e linha da
calibração), com valores inventados.

Uso (a partir de `src/firmware`):
    python3 -m unittest discover -s scripts/testes -v
"""

import io
import os
import sys
import tempfile
import unittest
from contextlib import redirect_stdout

PASTA_SCRIPTS = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, PASTA_SCRIPTS)
import medir_inicializacao as M  # noqa: E402


def boot(boot_ms, calib_ms, estado="sucesso", hora="18:58:25"):
    return [
        f'{hora} {{"tipo":"boot","ok":true,"boot_ms":{boot_ms},"prazo_ms":2000,"no_prazo":true}}',
        f'{hora} {{"status":"imu_iniciada","who_am_i":"0x68"}}',
        f'{hora} {{"status":"aguardando_largada"}}' if estado == "sucesso" else f"{hora} sem largada",
        f'{hora} {{"status":"calibracao","estado":"{estado}","duracao_ms":{calib_ms},"no_prazo":true}}',
    ]


def rodar(linhas, *args):
    f = tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False, encoding="utf-8")
    f.write("\n".join(linhas))
    f.close()
    saida = io.StringIO()
    with redirect_stdout(saida):
        codigo = M.main([f.name, *args])
    return codigo, saida.getvalue()


class TestLeitura(unittest.TestCase):
    def test_separa_um_boot_por_relatorio_e_ignora_o_que_vem_antes(self):
        linhas = ["lixo antes do boot", '{"status":"imu_iniciada","who_am_i":"0x68"}'] + boot(400, 157) + boot(410, 160)
        lista = M.boots(linhas)
        self.assertEqual(len(lista), 2)
        self.assertEqual(lista[0]["boot_ms"], 400)
        self.assertEqual(lista[0]["calibracao_ms"], 157)
        self.assertEqual(lista[1]["calibracao_ms"], 160)

    def test_log_do_painel_sem_relatorio_do_boot_conta_cada_calibracao_como_um_boot(self):
        # Formato do `robo.py logs`: hora e o JSON do robô; o relatório do boot não vai ao painel.
        linhas = [f'18:5{i}:25  {{"status":"calibracao","estado":"sucesso","duracao_ms":{150 + i},"no_prazo":true}}'
                  for i in range(3)]
        lista = M.boots(linhas)
        self.assertEqual([b["calibracao_ms"] for b in lista], [150, 151, 152])
        self.assertEqual(M.tempo_pronto(lista[0]), (None, True))  # sem boot_ms, o "pronto" fica sem valor

    def test_linhas_que_nao_sao_json_nao_atrapalham(self):
        linhas = ["micromouse: iniciando", "{quebrado"] + boot(400, 157)
        self.assertEqual(len(M.boots(linhas)), 1)

    def test_pronto_estimado_e_medido(self):
        b = M.boots(boot(400, 157))[0]
        self.assertEqual(M.tempo_pronto(b), (557, True))
        linhas = boot(400, 157)[:-2] + ['{"status":"aguardando_largada","pronto_ms":612}'] + boot(400, 157)[-1:]
        self.assertEqual(M.tempo_pronto(M.boots(linhas)[0]), (612, False))


class TestRelatorio(unittest.TestCase):
    def test_dez_boots_dentro_das_metas_saem_com_media_e_maximo(self):
        linhas = []
        for i in range(10):
            linhas += boot(400 + i, 150 + i)
        codigo, saida = rodar(linhas, "--minimo", "10")
        self.assertEqual(codigo, 0)
        self.assertIn("10 boot(s) no log.", saida)
        self.assertIn("| Autocalibração (RNF08) | 154 | 159 | 1000 | sim |", saida)
        self.assertIn("| Pronto para a largada (RNF09) | 559 | 568 | 2000 | sim |", saida)
        self.assertIn("limite inferior", saida)  # avisa que o "pronto" é estimado

    def test_calibracao_acima_da_meta_reprova(self):
        codigo, saida = rodar(boot(400, 157) + boot(400, 1200))
        self.assertEqual(codigo, 1)
        self.assertIn("| Autocalibração (RNF08) | 678 | 1200 | 1000 | não |", saida)

    def test_boot_que_nao_calibrou_reprova(self):
        codigo, saida = rodar(boot(400, 157) + boot(400, 300, estado="falha_giro"))
        self.assertEqual(codigo, 1)
        self.assertIn("falha_giro", saida)

    def test_log_do_painel_aprova_a_calibracao_e_deixa_o_pronto_sem_valor(self):
        linhas = [f'{{"status":"calibracao","estado":"sucesso","duracao_ms":{150 + i}}}' for i in range(10)]
        codigo, saida = rodar(linhas, "--minimo", "10")
        self.assertEqual(codigo, 0)
        self.assertIn("| Autocalibração (RNF08) | 154 | 159 | 1000 | sim |", saida)
        self.assertIn("| Pronto para a largada (RNF09) | — | — | 2000 | — |", saida)

    def test_menos_boots_que_o_minimo_reprova(self):
        codigo, saida = rodar(boot(400, 157), "--minimo", "10")
        self.assertEqual(codigo, 1)
        self.assertIn("Faltam boots", saida)

    def test_log_sem_boot_reprova(self):
        codigo, saida = rodar(["nada aqui"])
        self.assertEqual(codigo, 1)
        self.assertIn("0 boot(s)", saida)


if __name__ == "__main__":
    unittest.main()
