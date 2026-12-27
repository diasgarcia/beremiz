"""SDK mínimo do Beremiz para Python — emite protocolo NDJSON (BEREMIZ_EVENT)."""

from __future__ import annotations

import importlib.util
import json
import math
from pathlib import Path
import time
from types import ModuleType
from typing import Any, Callable, Sequence

PREFIXO = "BEREMIZ_EVENT "


class _Sessao:
    def __init__(self) -> None:
        self.ativa: bool = False
        self.finalizada: bool = False

    def emitir(self, payload: dict[str, Any]) -> None:
        print(f"{PREFIXO}{json.dumps(payload, ensure_ascii=False)}", flush=True)


_sessao = _Sessao()


def _formatar_valor(valor: Any) -> str:
    if isinstance(valor, bool):
        return "true" if valor else "false"
    if valor is None:
        return "null"
    if isinstance(valor, float) and math.isnan(valor):
        return "NaN"
    return repr(valor) if isinstance(valor, str) else str(valor)


def iniciar(
    *,
    arquivo_fonte: str,
    limite_ccn: int = 10,
    metodos: Sequence[str] = (),
    modo: str = "fundamentos",
) -> None:
    if _sessao.ativa and not _sessao.finalizada:
        raise RuntimeError("finalizar() deve ser chamado antes de iniciar nova sessão")
    _sessao.ativa = True
    _sessao.finalizada = False
    _sessao.emitir(
        {
            "tipo": "inicio",
            "arquivo": arquivo_fonte,
            "limite_ccn": limite_ccn,
            "metodos": list(metodos),
            "modo": modo,
        }
    )


def resultado(
    caso: str,
    esperado: Any,
    obtido: Any,
    delta: float | None = None,
) -> None:
    if not _sessao.ativa or _sessao.finalizada:
        raise RuntimeError("iniciar() deve ser chamado antes de resultado()")

    if delta is not None:
        passou = (
            isinstance(esperado, (int, float))
            and isinstance(obtido, (int, float))
            and abs(float(esperado) - float(obtido)) <= delta
        )
    else:
        passou = type(esperado) is type(obtido) and esperado == obtido
        if not passou and isinstance(esperado, (int, float)) and isinstance(obtido, (int, float)):
            if not isinstance(esperado, bool) and not isinstance(obtido, bool):
                passou = esperado == obtido

    _sessao.emitir(
        {
            "tipo": "teste",
            "caso": caso,
            "esperado": _formatar_valor(esperado),
            "obtido": _formatar_valor(obtido),
            "passou": bool(passou),
            "duracao_ns": 0,
        }
    )


def escala(caso: str, n: int, fn: Callable[[], Any]) -> None:
    """Mede tempo de execução (warm-up + mediana de 3) para observação de escala (não bloqueante)."""
    if not _sessao.ativa or _sessao.finalizada:
        raise RuntimeError("iniciar() deve ser chamado antes de escala()")
    t0 = time.perf_counter_ns()
    fn()
    warmup = max(1, time.perf_counter_ns() - t0)
    if warmup >= 250_000_000:
        duracao = warmup
    else:
        amostras: list[int] = []
        for _ in range(3):
            inicio = time.perf_counter_ns()
            fn()
            amostras.append(max(1, time.perf_counter_ns() - inicio))
        amostras.sort()
        duracao = amostras[1]
    _sessao.emitir(
        {
            "tipo": "escala",
            "caso": caso,
            "n": int(n),
            "duracao_ns": int(duracao),
        }
    )


def carregar_solucao(caminho_relativo: str) -> ModuleType:
    """Carrega o arquivo de solução do aluno a partir da raiz da trilha.

    Aceita caminhos relativos à raiz da trilha (ex.: 'exercicios/01_arrays_e_loops/exercicio_01.py')
    mesmo quando pastas começam com dígitos.
    """
    base = Path(__file__).resolve().parent
    alvo = Path(caminho_relativo)
    if not alvo.is_absolute():
        alvo = (base / alvo).resolve()
    if not alvo.is_file():
        raise FileNotFoundError(f"Arquivo de solução não encontrado: {alvo}")
    spec = importlib.util.spec_from_file_location("beremiz_solucao", alvo)
    if spec is None or spec.loader is None:
        raise ImportError(f"Não foi possível carregar o módulo: {alvo}")
    modulo = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(modulo)
    return modulo


def finalizar() -> None:
    if not _sessao.ativa or _sessao.finalizada:
        return
    _sessao.emitir({"tipo": "fim"})
    _sessao.finalizada = True
