"""Prática 03 — Detecção de Pico de Erros em Stream de Eventos

Enunciado:
Um monitor de incidentes analisa um stream ordenado por timestamp de erros de
serviço no formato (timestamp_s, codigo_erro) (por exemplo, (100, "503")).
Dada a largura máxima da janela temporal janela_segundos (inclusiva: eventos
com t_fim - t_inicio <= janela_segundos pertencem à mesma janela), implemente
a função maior_pico_erros_janela(eventos, janela_segundos), que devolve uma
tupla (max_erros, codigo_predominante) correspondente à janela de tempo com o
MAIOR número total de erros. Em caso de empate no total de erros entre janelas,
mantenha a primeira janela que atingiu o pico. Dentro da janela de pico, caso
dois códigos empatem na maior frequência, escolha o menor em ordem
lexicográfica. Para stream vazio, devolva (0, None). Não modifique a lista
recebida.

Exemplos:
    maior_pico_erros_janela([], 10) -> (0, None)
    maior_pico_erros_janela(
        [(10, "500"), (12, "503"), (15, "503"), (40, "500")],
        janela_segundos=10,
    ) -> (3, "503")
    maior_pico_erros_janela(
        [(1, "502"), (2, "500")],
        janela_segundos=5,
    ) -> (2, "500")

Restrições:
    0 <= len(eventos) <= 200_000
    0 <= janela_segundos <= 10**9
    eventos está ordenada por timestamp em ordem não-decrescente.
    Não modifique a lista recebida.
    Modo vida_real: a biblioteca padrão está liberada. Utilize
    collections.deque para expirar eventos fora da janela e
    collections.Counter para manter a frequência de cada código de erro.

Complexidade esperada:
    Tempo: O(n) — cada evento entra e sai do deque e do Counter uma única vez.
    Espaço extra: O(n) no pior caso para eventos simultâneos na mesma janela.
"""

from __future__ import annotations

from collections import Counter, deque


def _codigo_predominante(contagem: Counter[str]) -> str:
    """Retorna o código mais frequente, desempatando pelo menor lexicograficamente."""

    return min(contagem.items(), key=lambda par: (-par[1], par[0]))[0]


def maior_pico_erros_janela(
    eventos: list[tuple[int, str]],
    janela_segundos: int,
) -> tuple[int, str | None]:
    """Encontra o pico de erros em janela temporal e o código predominante."""

    if not eventos:
        return 0, None
    janela: deque[tuple[int, str]] = deque()
    contagem: Counter[str] = Counter()
    melhor_total = 0
    melhor_codigo: str | None = None
    for ts, codigo in eventos:
        janela.append((ts, codigo))
        contagem[codigo] += 1
        while janela and ts - janela[0][0] > janela_segundos:
            _, antigo = janela.popleft()
            contagem[antigo] -= 1
            if contagem[antigo] == 0:
                del contagem[antigo]
        if len(janela) > melhor_total:
            melhor_total = len(janela)
            melhor_codigo = _codigo_predominante(contagem)
    return melhor_total, melhor_codigo
