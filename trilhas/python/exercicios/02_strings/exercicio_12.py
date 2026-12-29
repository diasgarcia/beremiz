"""Exercício 12 — O Manuscrito Restaurado

Enunciado:
Um manuscrito chegou cheio de espaços sobrando nas bordas e sinais de
pontuação misturados ao texto. Implemente a função limpar_e_filtrar(texto),
que devolve uma tupla com duas NOVAS strings:
  1. texto_aparado: o texto original sem espaços (' ') no início e no fim
     (espaços internos, maiúsculas e pontuação permanecem intactos);
  2. texto_alfanumerico: apenas os caracteres alfanuméricos ASCII ('a'..'z',
     'A'..'Z' e '0'..'9') do texto, convertidos para minúsculas, mantendo a
     ordem original.
Faça o trim manualmente movendo dois índices a partir das bordas (inicio e
fim) e monte cada resultado com lista de partes + "".join(partes), sem usar
.strip(), .lstrip(), .rstrip(), .isalnum() ou expressões regulares.

Exemplos:
    limpar_e_filtrar("")                 -> ("", "")
    limpar_e_filtrar("    ")             -> ("", "")
    limpar_e_filtrar("  Ola, Mundo!  ")  -> ("Ola, Mundo!", "olamundo")
    limpar_e_filtrar("A-1, B-2!")        -> ("A-1, B-2!", "a1b2")
    limpar_e_filtrar("  ...  ")          -> ("...", "")
    limpar_e_filtrar("  a  ")            -> ("a", "a")

Restrições:
    0 <= len(texto) <= 100_000
    Considere apenas espaço simples ' ' como caractere de borda no trim.
    Considere apenas alfanuméricos ASCII ('a'..'z', 'A'..'Z', '0'..'9').
    Use índices manuais de borda e lista de partes + "".join(partes).
    Modo fundamentos: proibido texto.strip(), lstrip(), rstrip(), isalnum(),
    isalpha(), isdigit(), re, sum(), min(), max(), sorted(), map(), filter(),
    reduce(), dict, set, Counter e itertools.

Complexidade esperada:
    Tempo: O(n) — percurso linear pelas bordas e pelo trecho útil.
    Espaço extra: O(n) — buffers das duas novas strings.
"""

from __future__ import annotations


def limpar_e_filtrar(texto: str) -> tuple[str, str]:
    """Devolve (texto_sem_espacos_nas_bordas, alfanumericos_ascii_minusculos)."""

    inicio: int = 0
    fim: int = len(texto) - 1
    while inicio <= fim and texto[inicio] == " ":
        inicio += 1
    while fim >= inicio and texto[fim] == " ":
        fim -= 1

    aparado: list[str] = []
    filtrados: list[str] = []
    for i in range(inicio, fim + 1):
        caractere: str = texto[i]
        aparado.append(caractere)
        minuscula: str = caractere.lower()
        if ("a" <= minuscula <= "z") or ("0" <= minuscula <= "9"):
            filtrados.append(minuscula)
    return ("".join(aparado), "".join(filtrados))
