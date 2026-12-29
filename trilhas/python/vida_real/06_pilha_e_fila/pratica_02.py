"""Prática 02 — Normalizador de Caminhos Unix

Enunciado:
Um proxy HTTP precisa normalizar rotas Unix absolutas antes de aplicar regras
de autorização, eliminando barras repetidas ("//"), referências ao diretório
atual (".") e subindo um nível ao encontrar (".."), sem nunca ultrapassar a
raiz "/". Implemente a função normalizar_caminho_unix(caminho), que recebe uma
string de caminho e devolve o caminho canônico Unix (começando com "/" e sem
barra final, exceto quando o resultado é a própria raiz "/"). Para string
vazia, devolva "/".

Exemplos:
    normalizar_caminho_unix("")                  -> "/"
    normalizar_caminho_unix("/")                 -> "/"
    normalizar_caminho_unix("/a/./b/../../c/")   -> "/c"
    normalizar_caminho_unix("/home//foo/")       -> "/home/foo"
    normalizar_caminho_unix("/../")              -> "/"
    normalizar_caminho_unix("/a/b/c/..")         -> "/a/b"
    normalizar_caminho_unix("a/b/../c")          -> "/a/c"

Restrições:
    0 <= len(caminho) <= 100_000
    O resultado deve sempre usar separador '/' (padrão POSIX), mesmo em Windows.
    Não deve haver '//' no resultado (inclusive no início, diferente do caso
    especial POSIX '//foo' que deve virar '/foo').
    Modo vida_real: use posixpath da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — proporcional ao tamanho do caminho.
    Espaço extra: O(n) — construção da string normalizada.
"""

from __future__ import annotations

import posixpath


def normalizar_caminho_unix(caminho: str) -> str:
    """Normaliza um caminho para sua forma canônica POSIX começando em '/'."""

    if not caminho:
        return "/"
    absoluto = caminho if caminho.startswith("/") else f"/{caminho}"
    normalizado = posixpath.normpath(absoluto)
    if normalizado.startswith("//"):
        return "/" + normalizado.lstrip("/")
    return normalizado
