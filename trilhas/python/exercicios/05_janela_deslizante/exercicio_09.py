"""Exercício 09 — Caçador de Anagramas na Janela

Enunciado:
Dadas duas strings texto e padrao, implemente a função
encontrar_indices_anagramas(texto, padrao), que devolve em ordem crescente
todos os índices iniciais em texto onde começa uma substring que é um anagrama
de padrao (mesmos caracteres com exatamente as mesmas frequências). Se padrao
for vazia ou maior que texto, devolva []. Em vez de comparar mapas inteiros a
cada posição, mantenha um contador de quantos caracteres distintos já atingiram
a frequência exigida, verificando a cobertura em O(1) por passo.

Exemplos:
    encontrar_indices_anagramas("", "abc")           -> []
    encontrar_indices_anagramas("ab", "abc")         -> []
    encontrar_indices_anagramas("cbaebabacd", "abc") -> [0, 6]
    encontrar_indices_anagramas("abab", "ab")        -> [0, 1, 2]
    encontrar_indices_anagramas("aaaa", "aa")        -> [0, 1, 2]
    encontrar_indices_anagramas("abcdef", "xyz")     -> []

Restrições:
    0 <= len(texto), len(padrao) <= 200_000
    texto e padrao contêm letras minúsculas inglesas a-z.
    Se padrao for vazia ou len(padrao) > len(texto), devolva [].
    Não ordene substrings nem compare dicionários inteiros a cada passo.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n + m) — atualização de frequência e contador atendidos em O(1).
    Espaço extra: O(1) — mapas limitados ao alfabeto (além da lista de índices).
"""

from __future__ import annotations


def _atualizar_caractere(
    janela: dict[str, int],
    exigidos: dict[str, int],
    ch: str,
    delta: int,
    atendidos: int,
) -> int:
    """Atualiza a frequência de ch na janela e ajusta o total de caracteres atendidos."""

    if ch not in exigidos:
        return atendidos
    antes = janela.get(ch, 0)
    if antes == exigidos[ch]:
        atendidos -= 1
    depois = antes + delta
    janela[ch] = depois
    if depois == exigidos[ch]:
        atendidos += 1
    return atendidos


def encontrar_indices_anagramas(texto: str, padrao: str) -> list[int]:
    """Encontra todos os índices iniciais de anagramas de padrao em texto em O(n + m)."""

    m = len(padrao)
    n = len(texto)
    if m == 0 or m > n:
        return []
    exigidos: dict[str, int] = {}
    for ch in padrao:
        exigidos[ch] = exigidos.get(ch, 0) + 1
    janela: dict[str, int] = {}
    atendidos = 0
    necessarios = len(exigidos)
    indices: list[int] = []
    for dir, ch in enumerate(texto):
        atendidos = _atualizar_caractere(janela, exigidos, ch, 1, atendidos)
        if dir >= m:
            atendidos = _atualizar_caractere(janela, exigidos, texto[dir - m], -1, atendidos)
        if atendidos == necessarios:
            indices.append(dir - m + 1)
    return indices
