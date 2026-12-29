"""Prática 01 — Orquestrador de Build e Dependências de Pacotes

Enunciado:
Um sistema de build recebe um dicionário dependencias no formato
{pacote: [dep1, dep2, ...]}, onde cada pacote só pode ser compilado após todas
as suas dependências estarem prontas (uma dependência citada na lista pode não
aparecer como chave no dicionário — nesse caso ela não possui dependências
próprias e também deve ser compilada).
Implemente a função planejar_build(dependencias), usando
graphlib.TopologicalSorter da biblioteca padrão do Python, que devolve:
  - uma lista com a ordem de compilação de todos os pacotes, processando em
    ondas com desempate alfabético entre pacotes prontos no mesmo instante
    (prepare / sorted(get_ready()) / done);
  - None caso exista qualquer dependência circular (capturando
    graphlib.CycleError).
Para dicionário vazio, devolva [].

Exemplos:
    planejar_build({}) -> []
    planejar_build({"app": ["api", "ui"], "api": ["db"], "ui": []})
        -> ["db", "ui", "api", "app"]
    planejar_build({"a": ["b"], "b": ["a"]}) -> None

Restrições:
    0 <= número de pacotes <= 20_000
    Não modifique o dicionário recebido nem suas listas internas.
    Modo vida_real: biblioteca padrão liberada (graphlib.TopologicalSorter,
    graphlib.CycleError).

Complexidade esperada:
    Tempo: O(V log V + E) — ordenação topológica em ondas determinísticas.
    Espaço extra: O(V + E) — grafo interno do TopologicalSorter e saída.
"""

from __future__ import annotations

from graphlib import CycleError, TopologicalSorter


def planejar_build(dependencias: dict[str, list[str]]) -> list[str] | None:
    """Planeja a ordem determinística de build ou retorna None em caso de ciclo."""

    if not dependencias:
        return []

    sorter: TopologicalSorter[str] = TopologicalSorter()
    for pacote, deps in dependencias.items():
        sorter.add(pacote, *deps)

    try:
        sorter.prepare()
    except CycleError:
        return None

    ordem: list[str] = []
    while sorter.is_active():
        prontos = sorted(sorter.get_ready())
        for pacote in prontos:
            ordem.append(pacote)
            sorter.done(pacote)

    return ordem
