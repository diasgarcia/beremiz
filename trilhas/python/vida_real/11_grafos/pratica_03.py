"""Prática 03 — Análise de Impacto em Cascata (Blast Radius)

Enunciado:
O mapa de arquitetura de uma empresa descreve dependências no formato
{servico: [dep1, dep2, ...]}, significando que servico depende de cada item da
sua lista. Quando um servico_afetado cai, qualquer serviço que depende dele
diretamente cai na camada 1, qualquer serviço que depende de alguém da camada 1
cai na camada 2, e assim por diante.
Implemente a função analisar_impacto_cascata(dependencias, servico_afetado),
que inverte o grafo para o grafo de dependentes usando defaultdict(set), executa
BFS por camadas com deque (lidando seguramente com ciclos entre serviços) e
devolve um dicionário com as chaves exatas:
  - "servico_afetado": nome do serviço que caiu;
  - "total_impactados": número total de outros serviços atingidos (exclui o
    próprio servico_afetado);
  - "profundidade_maxima": quantidade de camadas de propagação (0 se nenhum
    outro serviço for impactado);
  - "camadas": lista de listas de nomes ordenados alfabeticamente, uma por
    camada de propagação (vazia se ninguém for impactado).

Exemplos:
    analisar_impacto_cascata({"api": ["db"], "web": ["api"]}, "db")
        -> {
            "servico_afetado": "db",
            "total_impactados": 2,
            "profundidade_maxima": 2,
            "camadas": [["api"], ["web"]],
        }

Restrições:
    0 <= número de serviços <= 20_000
    O mapa de serviços pode conter ciclos (ex.: A depende de B e B de A) e
    auto-dependências; cada serviço deve aparecer em no máximo uma camada.
    Não modifique o dicionário recebido.
    Modo vida_real: biblioteca padrão liberada (defaultdict, deque, sorted).

Complexidade esperada:
    Tempo: O(V log V + E) — inversão O(V + E), BFS O(V + E) e ordenação das camadas.
    Espaço extra: O(V + E) — grafo reverso, visitados e camadas de saída.
"""

from __future__ import annotations

from collections import defaultdict, deque
from typing import Any


def _construir_grafo_reverso(
    dependencias: dict[str, list[str]],
) -> defaultdict[str, set[str]]:
    dependentes: defaultdict[str, set[str]] = defaultdict(set)
    for servico, deps in dependencias.items():
        for dep in deps:
            dependentes[dep].add(servico)
    return dependentes


def _proxima_camada(
    fila: deque[str],
    dependentes: defaultdict[str, set[str]],
    visitados: set[str],
) -> list[str]:
    camada: list[str] = []
    for _ in range(len(fila)):
        atual = fila.popleft()
        for dependente in dependentes.get(atual, ()):
            if dependente not in visitados:
                visitados.add(dependente)
                camada.append(dependente)
    camada.sort()
    fila.extend(camada)
    return camada


def analisar_impacto_cascata(
    dependencias: dict[str, list[str]],
    servico_afetado: str,
) -> dict[str, Any]:
    """Calcula os serviços impactados por camada quando servico_afetado cai."""

    dependentes = _construir_grafo_reverso(dependencias)
    visitados: set[str] = {servico_afetado}
    fila: deque[str] = deque([servico_afetado])
    camadas: list[list[str]] = []

    while fila:
        camada = _proxima_camada(fila, dependentes, visitados)
        if camada:
            camadas.append(camada)

    return {
        "servico_afetado": servico_afetado,
        "total_impactados": len(visitados) - 1,
        "profundidade_maxima": len(camadas),
        "camadas": camadas,
    }
