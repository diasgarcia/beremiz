"""Exercício 07 — As Palavras do Manuscrito

Enunciado:
Ao transcrever um manuscrito, o escriba quer padronizar os espaços e contar
quantas palavras há no texto. Implemente a função normalizar_e_contar(texto),
que devolve a tupla (normalizado, total_palavras):
  normalizado: texto com todo bloco de espaços consecutivos reduzido a um único
               espaço, sem espaços no início nem no fim; "" para texto vazio ou
               só com espaços;
  total_palavras: quantidade de palavras, sendo palavra uma sequência maximal
                  de caracteres diferentes de espaço (pontuação e dígitos
                  fazem parte da palavra; caixa preservada).
O único caractere de espaço considerado é o espaço comum (' ').
Use uma máquina de estados dentro/fora de palavra para contar as palavras e
montar o texto normalizado. Monte o normalizado com uma lista de partes
(append) e um único "".join(partes) no final; não concatene strings no laço.

Exemplos:
    normalizar_e_contar("")                      -> ("", 0)
    normalizar_e_contar("   ")                   -> ("", 0)
    normalizar_e_contar("a")                     -> ("a", 1)
    normalizar_e_contar("  Caravana  ")          -> ("Caravana", 1)
    normalizar_e_contar("O   Homem   que   Calculava") -> ("O Homem que Calculava", 4)
    normalizar_e_contar("Ola, mundo!")           -> ("Ola, mundo!", 2)
    normalizar_e_contar("  ...   ---  ")         -> ("... ---", 2)

Restrições:
    0 <= len(texto) <= 100_000
    texto contém apenas caracteres ASCII imprimíveis; o único espaço é ' '.
    Maiúsculas/minúsculas e pontuação são preservadas no normalizado.
    Use transição de estado dentro/fora de palavra e lista de partes + join.
    Modo fundamentos: proibido texto.split(), texto.strip(), texto.lstrip(),
    texto.rstrip(), texto.replace(), texto.count() e também sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e atalhos como texto[::-1].

Complexidade esperada:
    Tempo: O(n) — uma passada pelo texto.
    Espaço extra: O(n) — lista de partes e a nova string normalizada.
"""

from __future__ import annotations


def normalizar_e_contar(texto: str) -> tuple[str, int]:
    """Devolve (texto normalizado, total de palavras)."""

    partes: list[str] = []
    total_palavras: int = 0
    em_palavra: bool = False
    for caractere in texto:
        if caractere == " ":
            em_palavra = False
            continue
        if not em_palavra:
            if partes:
                partes.append(" ")
            total_palavras += 1
            em_palavra = True
        partes.append(caractere)
    return "".join(partes), total_palavras
