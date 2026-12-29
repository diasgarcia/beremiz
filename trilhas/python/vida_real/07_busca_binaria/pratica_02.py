"""Prática 02 — Git Bisect Simplificado

Enunciado:
Uma regressão apareceu na suíte de testes de um repositório com histórico
linear de commits (do mais antigo ao mais recente). A função
esta_quebrado(commit_hash) devolve False para todos os commits antes da
regressão e True a partir do primeiro commit quebrado até o último.
Implemente a função encontrar_primeiro_commit_quebrado(commits, esta_quebrado),
que devolve o hash do primeiro commit em que esta_quebrado(commit) é True, ou
None se a lista estiver vazia ou se nenhum commit estiver quebrado. Execute no
máximo O(log n) chamadas à função esta_quebrado usando bisect.bisect_left com
o parâmetro key=.

Exemplos:
    encontrar_primeiro_commit_quebrado([], fn)                       -> None
    encontrar_primeiro_commit_quebrado(["c1", "c2", "c3"], lambda c: c >= "c2") -> "c2"
    encontrar_primeiro_commit_quebrado(["c1", "c2", "c3"], lambda c: False)     -> None
    encontrar_primeiro_commit_quebrado(["c1", "c2", "c3"], lambda c: True)      -> "c1"

Restrições:
    0 <= len(commits) <= 100_000
    esta_quebrado é monotônica sobre commits: [False, ..., False, True, ..., True].
    Não modifique a lista commits recebida.
    Faça apenas O(log n) chamadas a esta_quebrado.
    Modo vida_real: use bisect.bisect_left com key= (Python 3.10+).

Complexidade esperada:
    Tempo: O(log n) chamadas ao predicado esta_quebrado.
    Espaço extra: O(1).
"""

from __future__ import annotations

from bisect import bisect_left
from collections.abc import Callable


def encontrar_primeiro_commit_quebrado(
    commits: list[str],
    esta_quebrado: Callable[[str], bool],
) -> str | None:
    """Encontra o primeiro commit quebrado em O(log n) testes via bisect_left."""

    indice = bisect_left(commits, True, key=esta_quebrado)
    if indice == len(commits):
        return None
    return commits[indice]
