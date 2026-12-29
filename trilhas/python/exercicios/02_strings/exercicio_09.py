"""Exercício 09 — O Selo Comum dos Manuscritos

Enunciado:
Antes de catalogar um maço de manuscritos, o escriba mede quantas letras
iniciais todos os títulos compartilham na mesma posição, da esquerda para a
direita. Implemente a função comprimento_prefixo_comum(palavras), que recebe
uma lista de strings e devolve o comprimento do maior prefixo comum a todas
elas.
Regras:
  - lista vazia devolve 0;
  - lista com uma única palavra devolve len(palavras[0]);
  - a comparação é sensível a caixa ('A' e 'a' são diferentes);
  - se alguma palavra for vazia ou divergir já no índice 0, o retorno é 0.
Compare as palavras coluna a coluna (índice por índice), validando primeiro
se o índice ainda está dentro de cada palavra antes de ler o caractere. Não
modifique a lista recebida.

Exemplos:
    comprimento_prefixo_comum([])                           -> 0
    comprimento_prefixo_comum(["manuscrito"])               -> 10
    comprimento_prefixo_comum(["flor", "floresta", "fluxo"]) -> 2
    comprimento_prefixo_comum(["casa", "carro", "cama"])    -> 2
    comprimento_prefixo_comum(["sol", "lua"])               -> 0
    comprimento_prefixo_comum(["abc", ""])                  -> 0
    comprimento_prefixo_comum(["Casa", "casa"])             -> 0

Restrições:
    0 <= len(palavras) <= 5_000
    0 <= len(palavras[i]) <= 5_000
    Não modifique a lista recebida.
    Compare coluna a coluna verificando limites antes de indexar.
    Modo fundamentos: proibido os.path.commonprefix(), zip(), min(), max(),
    sum(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e startswith().

Complexidade esperada:
    Tempo: O(k * m) no pior caso, onde k = len(palavras) e m = tamanho da
    primeira palavra.
    Espaço extra: O(1) — apenas índices.
"""

from __future__ import annotations


def comprimento_prefixo_comum(palavras: list[str]) -> int:
    """Devolve o comprimento do maior prefixo comum a todas as palavras."""

    if not palavras:
        return 0
    primeira: str = palavras[0]
    total_palavras: int = len(palavras)
    for coluna in range(len(primeira)):
        caractere: str = primeira[coluna]
        for linha in range(1, total_palavras):
            if coluna >= len(palavras[linha]) or palavras[linha][coluna] != caractere:
                return coluna
    return len(primeira)
