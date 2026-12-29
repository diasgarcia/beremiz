"""Exercício 07 — O Menor Elo da Roda Girada

Enunciado:
Um array de inteiros distintos originalmente ordenado em ordem crescente foi
rotacionado para a direita entre 1 e n vezes (por exemplo, [0, 1, 2, 4, 5, 6, 7]
pode se tornar [4, 5, 6, 7, 0, 1, 2]). Implemente a função
encontrar_minimo_rotacionado(nums), que devolve o menor elemento do array em
tempo O(log n). Para array vazio, devolva None. Trate a lista recebida como
somente leitura.

Exemplos:
    encontrar_minimo_rotacionado([])                    -> None
    encontrar_minimo_rotacionado([5])                   -> 5
    encontrar_minimo_rotacionado([2, 1])                -> 1
    encontrar_minimo_rotacionado([3, 4, 5, 1, 2])       -> 1
    encontrar_minimo_rotacionado([4, 5, 6, 7, 0, 1, 2]) -> 0
    encontrar_minimo_rotacionado([11, 13, 15, 17])      -> 11

Restrições:
    0 <= len(nums) <= 100_000
    -10**9 <= nums[i] <= 10**9
    Todos os elementos de nums são distintos.
    Não modifique a lista nums recebida.
    Compare nums[meio] com nums[direita] para decidir qual metade contém o pivô.
    Modo fundamentos: proibido usar busca binária pronta da biblioteca padrão.

Complexidade esperada:
    Tempo: O(log n) — descarte de metade a cada iteração.
    Espaço extra: O(1) — apenas ponteiros do intervalo.
"""

from __future__ import annotations


def encontrar_minimo_rotacionado(nums: list[int]) -> int | None:
    """Devolve o menor valor em um array ordenado rotacionado sem duplicados."""

    if not nums:
        return None

    esq = 0
    direita = len(nums) - 1

    while esq < direita:
        meio = esq + (direita - esq) // 2
        if nums[meio] > nums[direita]:
            esq = meio + 1
        else:
            direita = meio

    return nums[esq]
