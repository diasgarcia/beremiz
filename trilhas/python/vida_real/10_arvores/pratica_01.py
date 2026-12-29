"""Prática 01 — Menu Hierárquico a partir de Registros Planos

Enunciado:
O banco de dados de um e-commerce devolve categorias como uma lista plana de
dicionários, cada um no formato {"id": int, "nome": str, "pai_id": int | None}.
Os registros podem chegar em qualquer ordem (um filho pode aparecer antes do
próprio pai).
Implemente a função construir_arvore_categorias(registros), que monta a árvore
hierárquica de categorias em O(n), devolvendo uma lista com os nós raiz no
formato:
    {"id": int, "nome": str, "filhos": [...]}
Preserve a ordem de aparição original entre irmãos e entre raízes. Registros
cujo pai_id é None ou aponta para um id inexistente na entrada devem aparecer
como raízes. Não modifique os dicionários recebidos na lista de entrada.

Exemplos:
    construir_arvore_categorias([]) -> []
    construir_arvore_categorias([
        {"id": 2, "nome": "Notebooks", "pai_id": 1},
        {"id": 1, "nome": "Eletrônicos", "pai_id": None},
    ])
        -> [{"id": 1, "nome": "Eletrônicos", "filhos": [
                {"id": 2, "nome": "Notebooks", "filhos": []}
            ]}]

Restrições:
    0 <= len(registros) <= 50_000
    Os ids dos registros são inteiros únicos.
    Não modifique a lista nem os dicionários de entrada.
    Modo vida_real: biblioteca padrão liberada (dict, defaultdict, comprehensions).

Complexidade esperada:
    Tempo: O(n) — duas passadas lineares indexadas por dicionário.
    Espaço extra: O(n) — mapa de nós e árvore resultante.
"""

from __future__ import annotations

from typing import Any


def construir_arvore_categorias(
    registros: list[dict[str, Any]],
) -> list[dict[str, Any]]:
    """Reconstrói a hierarquia de categorias a partir de registros planos."""

    nos: dict[int, dict[str, Any]] = {
        int(reg["id"]): {
            "id": int(reg["id"]),
            "nome": str(reg["nome"]),
            "filhos": [],
        }
        for reg in registros
    }
    raizes: list[dict[str, Any]] = []

    for reg in registros:
        no = nos[int(reg["id"])]
        pai_id = reg.get("pai_id")
        if pai_id is not None and int(pai_id) in nos:
            nos[int(pai_id)]["filhos"].append(no)
        else:
            raizes.append(no)

    return raizes
