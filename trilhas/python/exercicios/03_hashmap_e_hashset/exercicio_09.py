"""Exercício 09 — A Cifra dos Dois Escribas

Enunciado:
Dois escribas usam cifras de substituição de letras: duas strings origem e
destino são isomórficas quando cada caractere de origem pode ser substituído
de forma consistente por um único caractere de destino, preservando a ordem,
e nenhum par de caracteres distintos de origem aponta para o mesmo caractere
em destino (mapeamento bijetor 1 para 1).
Implemente a função sao_isomorficas(origem, destino), que devolve True se
existir essa bijeção entre origem e destino, e False caso contrário.
Regras:
  - strings de tamanhos diferentes não são isomórficas (devolva False);
  - strings vazias ("", "") são isomórficas (devolva True);
  - um caractere pode mapear para si mesmo;
  - valide os dois sentidos usando dois dicionários (origem -> destino e
    destino -> origem).

Exemplos:
    sao_isomorficas("", "")          -> True
    sao_isomorficas("a", "b")        -> True
    sao_isomorficas("egg", "add")    -> True
    sao_isomorficas("foo", "bar")    -> False
    sao_isomorficas("paper", "title")-> True
    sao_isomorficas("ab", "aa")      -> False
    sao_isomorficas("badc", "baba")  -> False

Restrições:
    0 <= len(origem), len(destino) <= 100_000
    Suporta qualquer caractere ASCII ou Unicode.
    Valide a bijeção nas duas direções com dois dicts.
    Modo fundamentos: proibido sorted(), .sort() e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = len(origem).
    Espaço extra: O(k), onde k é o número de caracteres distintos.
"""

from __future__ import annotations


def sao_isomorficas(origem: str, destino: str) -> bool:
    """Devolve True se existir bijeção caractere a caractere entre origem e destino."""

    if len(origem) != len(destino):
        return False
    origem_para_destino: dict[str, str] = {}
    destino_para_origem: dict[str, str] = {}
    for c_orig, c_dest in zip(origem, destino):
        if c_orig in origem_para_destino and origem_para_destino[c_orig] != c_dest:
            return False
        if c_dest in destino_para_origem and destino_para_origem[c_dest] != c_orig:
            return False
        origem_para_destino[c_orig] = c_dest
        destino_para_origem[c_dest] = c_orig
    return True
