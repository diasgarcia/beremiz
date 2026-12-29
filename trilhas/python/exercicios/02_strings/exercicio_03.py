"""Exercício 03 — O Espelho do Manuscrito

Enunciado:
O escriba quer conferir o manuscrito no espelho: além de registrar o texto
ao contrário, precisa saber se o texto é um palíndromo (lido da mesma forma
de trás para frente, com os caracteres exatamente iguais, diferenciando
maiúsculas de minúsculas). Implemente a função inverter_e_palindromo(texto),
que devolve a tupla (invertido, eh_palindromo):
  invertido: nova string com os caracteres de texto em ordem inversa;
  eh_palindromo: True se texto for igual ao seu inverso, False caso contrário.
Para texto vazio ou de um caractere, invertido é o próprio texto ("" ou o
caractere) e eh_palindromo é True.

Percorra o texto manualmente: construa o inverso de trás para frente com uma
lista de partes e um único "".join(partes); verifique o palíndromo comparando
as extremidades (texto[i] com texto[n - 1 - i]) por no máximo n // 2
comparações.

Exemplos:
    inverter_e_palindromo("")          -> ("", True)
    inverter_e_palindromo("a")         -> ("a", True)
    inverter_e_palindromo("ab")        -> ("ba", False)
    inverter_e_palindromo("arara")     -> ("arara", True)
    inverter_e_palindromo("Arara")     -> ("ararA", False)
    inverter_e_palindromo("Caravana")  -> ("anavaraC", False)
    inverter_e_palindromo("12321")     -> ("12321", True)

Restrições:
    0 <= len(texto) <= 100_000
    texto contém apenas caracteres ASCII imprimíveis (sem acentos).
    A comparação de palíndromo diferencia maiúsculas de minúsculas e considera
    todos os caracteres (inclusive espaços).
    Construa o invertido percorrendo o texto de trás para frente e acumule
    as partes em uma lista com append, finalizando com um único
    "".join(partes). Não use resultado += caractere dentro do laço.
    Verifique o palíndromo comparando as extremidades (no máximo n // 2
    comparações), sem comparar com a string invertida.
    Modo fundamentos: proibido sum(), min(), max(), sorted(), map(),
    filter(), reduce(), dict, set, Counter, re, itertools e atalhos como
    texto[::-1], reversed(), texto.replace() e texto.translate().

Complexidade esperada:
    Tempo: O(n) — uma passada para inverter e até n // 2 comparações.
    Espaço extra: O(n) — a lista de partes e a nova string invertida.
"""

from __future__ import annotations


def inverter_e_palindromo(texto: str) -> tuple[str, bool]:
    """Devolve (texto invertido, True se texto for palíndromo)."""

    partes: list[str] = []
    for i in range(len(texto) - 1, -1, -1):
        partes.append(texto[i])
    invertido: str = "".join(partes)
    esquerda: int = 0
    direita: int = len(texto) - 1
    while esquerda < direita:
        if texto[esquerda] != texto[direita]:
            return invertido, False
        esquerda += 1
        direita -= 1
    return invertido, True
