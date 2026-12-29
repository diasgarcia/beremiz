"""Exercício 09 — A Capacidade Mínima da Caravana

Enunciado:
Uma esteira carrega pacotes com pesos inteiros positivos dados pela lista
pesos, que devem ser embarcados exatamente na ordem em que aparecem (sem
reordenar nem dividir um pacote). A cada dia, a caravana carrega pacotes
consecutivos enquanto a soma dos pesos do dia não ultrapassar a capacidade C.
Implemente a função capacidade_minima_envio(pesos, dias), que devolve a menor
capacidade inteira C necessária para transportar todos os pacotes em até dias
dias. Para lista vazia, devolva 0. Trate a lista recebida como somente leitura.

Exemplos:
    capacidade_minima_envio([], 3)                             -> 0
    capacidade_minima_envio([10], 1)                           -> 10
    capacidade_minima_envio([1, 2, 3, 4, 5, 6, 7, 8, 9, 10], 5) -> 15
    capacidade_minima_envio([3, 2, 2, 4, 1, 4], 3)             -> 6
    capacidade_minima_envio([1, 2, 3, 1, 1], 4)                -> 3

Restrições:
    0 <= len(pesos) <= 50_000
    1 <= pesos[i] <= 10**6
    1 <= dias <= 50_000
    Não modifique a lista pesos recebida.
    Aplique busca binária no espaço de respostas [max(pesos), sum(pesos)] com
    uma função auxiliar de viabilidade monotônica.
    Modo fundamentos: proibido usar busca binária pronta da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n log(soma_pesos)) — busca binária sobre a capacidade com teste O(n).
    Espaço extra: O(1) — apenas acumuladores escalares.
"""

from __future__ import annotations


def _cabe_em_dias(pesos: list[int], dias: int, capacidade: int) -> bool:
    dias_usados = 1
    carga_atual = 0
    for peso in pesos:
        if carga_atual + peso > capacidade:
            dias_usados += 1
            carga_atual = peso
        else:
            carga_atual += peso
    return dias_usados <= dias


def capacidade_minima_envio(pesos: list[int], dias: int) -> int:
    """Encontra a menor capacidade diária para enviar todos os pacotes em até dias."""

    if not pesos:
        return 0

    esq = max(pesos)
    direita = sum(pesos)

    while esq < direita:
        meio = esq + (direita - esq) // 2
        if _cabe_em_dias(pesos, dias, meio):
            direita = meio
        else:
            esq = meio + 1

    return esq
