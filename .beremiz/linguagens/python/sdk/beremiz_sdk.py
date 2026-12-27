"""SDK mínimo do Beremiz para Python — emite protocolo NDJSON (BEREMIZ_EVENT)."""

from __future__ import annotations

import json
import math
import time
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
    """Mede tempo de execução para observação empírica de escala (não bloqueante)."""
    if not _sessao.ativa or _sessao.finalizada:
        raise RuntimeError("iniciar() deve ser chamado antes de escala()")
    inicio = time.perf_counter_ns()
    fn()
    duracao = max(1, time.perf_counter_ns() - inicio)
    _sessao.emitir(
        {
            "tipo": "escala",
            "caso": caso,
            "n": int(n),
            "duracao_ns": int(duracao),
        }
    )


def finalizar() -> None:
    if not _sessao.ativa or _sessao.finalizada:
        return
    _sessao.emitir({"tipo": "fim"})
    _sessao.finalizada = True
