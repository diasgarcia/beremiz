"""Prática 03 — Índice Invertido de Catálogo por Tags

Enunciado:
Um motor de busca interno precisa indexar documentos por suas tags para
responder consultas instantaneamente ("quais documentos possuem a tag X?").
Implemente a função construir_indice_tags(documentos), que recebe uma lista
de pares (doc_id, tags) — onde doc_id é uma string e tags é uma lista de
strings — e devolve um índice invertido dict[str, list[str]] mapeando cada
tag normalizada para a lista ordenada e sem repetições dos doc_ids que a
possuem.
Regras:
  - normalize cada tag removendo espaços nas bordas e convertendo para
    minúsculas (.strip().lower());
  - ignore tags vazias após a normalização;
  - se o mesmo documento repetir a mesma tag (mesmo em caixas diferentes),
    o doc_id deve aparecer apenas uma vez na lista daquela tag;
  - se um documento não tiver nenhuma tag válida, ele simplesmente não
    aparece no índice;
  - devolva um dict comum (não defaultdict) e não modifique a entrada.

Exemplos:
    construir_indice_tags([]) -> {}
    construir_indice_tags([
        ("doc-2", ["Python", " algoritmos ", "python"]),
        ("doc-1", ["python", "HashMap", ""]),
    ]) -> {
        "python": ["doc-1", "doc-2"],
        "algoritmos": ["doc-2"],
        "hashmap": ["doc-1"],
    }

Restrições:
    0 <= len(documentos) <= 50_000
    Não modifique a lista recebida nem as listas internas de tags.
    Use collections.defaultdict(set) e dict comprehension com sorted().
    Modo vida_real: a biblioteca padrão está liberada.

Complexidade esperada:
    Tempo: O(T + sum(d_i log d_i)), onde T é o total de ocorrências de tags
    e d_i é a quantidade de documentos distintos associados à tag i.
    Espaço extra: O(T) — conjuntos e listas do índice invertido.
"""

from __future__ import annotations

from collections import defaultdict


def construir_indice_tags(
    documentos: list[tuple[str, list[str]]],
) -> dict[str, list[str]]:
    """Constrói um índice invertido tag -> lista ordenada de doc_ids únicos."""

    indice: defaultdict[str, set[str]] = defaultdict(set)
    for doc_id, tags in documentos:
        for tag_raw in tags:
            tag: str = tag_raw.strip().lower()
            if tag:
                indice[tag].add(doc_id)
    return {tag: sorted(doc_ids) for tag, doc_ids in indice.items()}
