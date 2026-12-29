"""Prática 03 — Analisador de Espaço em Disco Hierárquico

Enunciado:
Uma ferramenta de observabilidade coleta o inventário de um diretório como uma
árvore de dicionários onde cada entrada tem um dos dois formatos:
  - Arquivo: {"tipo": "arquivo", "nome": str, "tamanho": int}
  - Diretório: {"tipo": "diretorio", "nome": str, "filhos": list[dict]}
Implemente a função analisar_diretorio(raiz, limite_bytes), que percorre toda a
hierarquia usando pathlib.PurePosixPath para montar os caminhos completos e
devolve um dicionário com as chaves exatas:
  - "tamanho_total": soma dos tamanhos em bytes de todos os arquivos;
  - "total_arquivos": quantidade total de arquivos na árvore;
  - "arquivos_grandes": lista de tuplas (caminho_str, tamanho) para todos os
    arquivos com tamanho >= limite_bytes, ordenada por tamanho decrescente e,
    em caso de empate, por caminho crescente.

Exemplos:
    analisar_diretorio({"tipo": "diretorio", "nome": "app", "filhos": []}, 100)
        -> {"tamanho_total": 0, "total_arquivos": 0, "arquivos_grandes": []}
    Raiz "app" com arquivo "main.py" (500) e pasta "logs" com "err.log" (2000),
    limite_bytes=1000:
        -> {
            "tamanho_total": 2500,
            "total_arquivos": 2,
            "arquivos_grandes": [("app/logs/err.log", 2000)],
        }

Restrições:
    1 <= número de nós <= 50_000
    0 <= tamanho <= 10**12
    0 <= limite_bytes <= 10**12
    Não modifique os dicionários de entrada.
    Modo vida_real: biblioteca padrão liberada (pathlib.PurePosixPath, sorted).

Complexidade esperada:
    Tempo: O(n + k log k), onde n é o total de nós e k o de arquivos grandes.
    Espaço extra: O(h + k) — pilha de recursão e lista de arquivos grandes.
"""

from __future__ import annotations

from pathlib import PurePosixPath
from typing import Any


def _percorrer(
    no: dict[str, Any],
    caminho_atual: PurePosixPath,
    limite_bytes: int,
    grandes: list[tuple[str, int]],
) -> tuple[int, int]:
    if no["tipo"] == "arquivo":
        tamanho = int(no["tamanho"])
        if tamanho >= limite_bytes:
            grandes.append((str(caminho_atual), tamanho))
        return tamanho, 1

    tamanho_total = 0
    total_arquivos = 0
    for filho in no.get("filhos", []):
        sub_tamanho, sub_arquivos = _percorrer(
            filho,
            caminho_atual / str(filho["nome"]),
            limite_bytes,
            grandes,
        )
        tamanho_total += sub_tamanho
        total_arquivos += sub_arquivos
    return tamanho_total, total_arquivos


def analisar_diretorio(
    raiz: dict[str, Any],
    limite_bytes: int,
) -> dict[str, Any]:
    """Calcula tamanho total, contagem de arquivos e lista de arquivos grandes."""

    grandes: list[tuple[str, int]] = []
    caminho_inicial = PurePosixPath(str(raiz["nome"]))
    tamanho_total, total_arquivos = _percorrer(
        raiz, caminho_inicial, limite_bytes, grandes
    )
    grandes.sort(key=lambda item: (-item[1], item[0]))
    return {
        "tamanho_total": tamanho_total,
        "total_arquivos": total_arquivos,
        "arquivos_grandes": grandes,
    }
