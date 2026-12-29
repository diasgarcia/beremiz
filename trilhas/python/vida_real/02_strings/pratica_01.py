"""Prática 01 — Gerador de Slug de URL

Enunciado:
Um sistema de blog e documentação precisa converter títulos escritos por
pessoas em slugs seguros para URLs (por exemplo, para rotas como
/artigos/introducao-a-python-3). Implemente a função gerar_slug(titulo), que
devolve uma nova string normalizada seguindo as regras abaixo:
  - remova acentos e diacríticos convertendo para ASCII puro (unicodedata
    NFKD + codificação ASCII ignorando marcas combinantes);
  - converta todas as letras para minúsculas;
  - substitua qualquer sequência de um ou mais caracteres que não sejam
    letras ASCII ('a'..'z') ou dígitos ('0'..'9') por um único hífen '-';
  - remova hífens sobrando no início e no fim do resultado;
  - se não restar nenhum caractere alfanumérico, devolva "".

Exemplos:
    gerar_slug("")                                        -> ""
    gerar_slug("   !!! ---   ")                           -> ""
    gerar_slug("Introdução à Programação em Python 3!")   -> "introducao-a-programacao-em-python-3"
    gerar_slug("  Olá,   Mundo---2026!  ")                -> "ola-mundo-2026"
    gerar_slug("Café & Pão (edição #1)")                  -> "cafe-pao-edicao-1"
    gerar_slug("C++ vs Python_3.12")                      -> "c-vs-python-3-12"

Restrições:
    0 <= len(titulo) <= 100_000
    Use ferramentas idiomáticas da biblioteca padrão (unicodedata, re,
    métodos nativos de string).
    Modo vida_real: a biblioteca padrão está liberada.

Complexidade esperada:
    Tempo: O(n) — normalização, substituição por regex linear e strip.
    Espaço extra: O(n) — strings normalizadas.
"""

from __future__ import annotations

import re
import unicodedata

_NAO_ALFANUMERICO = re.compile(r"[^a-z0-9]+")


def gerar_slug(titulo: str) -> str:
    """Gera um slug ASCII minúsculo separado por hífens a partir de titulo."""

    normalizado: str = (
        unicodedata.normalize("NFKD", titulo)
        .encode("ascii", "ignore")
        .decode("ascii")
        .lower()
    )
    return _NAO_ALFANUMERICO.sub("-", normalizado).strip("-")
