"""Prática 01 — Consulta em Tabela de Faixas de Imposto

Enunciado:
Um sistema fiscal classifica uma base de cálculo inteira valor usando duas
listas paralelas:
  - limites: lista estritamente crescente com os valores de corte das faixas;
  - aliquotas: lista com len(limites) + 1 alíquotas correspondentes às faixas:
      * valor < limites[0]                      -> aliquotas[0]
      * limites[i - 1] <= valor < limites[i]    -> aliquotas[i]
      * valor >= limites[-1]                    -> aliquotas[-1]
Implemente a função consultar_aliquota_faixa(valor, limites, aliquotas), que
devolve a alíquota correspondente usando bisect.bisect_right em O(log n).
Se aliquotas estiver vazia, devolva 0. Trate as listas como somente leitura.

Exemplos:
    consultar_aliquota_faixa(500,  [1000, 2500, 5000], [0, 10, 20, 30]) -> 0
    consultar_aliquota_faixa(1000, [1000, 2500, 5000], [0, 10, 20, 30]) -> 10
    consultar_aliquota_faixa(2499, [1000, 2500, 5000], [0, 10, 20, 30]) -> 10
    consultar_aliquota_faixa(2500, [1000, 2500, 5000], [0, 10, 20, 30]) -> 20
    consultar_aliquota_faixa(9000, [1000, 2500, 5000], [0, 10, 20, 30]) -> 30

Restrições:
    0 <= len(limites) <= 100_000
    Quando aliquotas não é vazia, len(aliquotas) == len(limites) + 1.
    limites está em ordem estritamente crescente.
    Não modifique as listas recebidas.
    Modo vida_real: use bisect.bisect_right da biblioteca padrão.

Complexidade esperada:
    Tempo: O(log n) — busca binária direta nos cortes de faixa.
    Espaço extra: O(1).
"""

from __future__ import annotations

from bisect import bisect_right


def consultar_aliquota_faixa(
    valor: int,
    limites: list[int],
    aliquotas: list[int],
) -> int:
    """Devolve a alíquota da faixa correspondente a valor usando bisect_right."""

    if not aliquotas:
        return 0
    indice = bisect_right(limites, valor)
    return aliquotas[indice]
