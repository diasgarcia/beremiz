"""Testes do Exercício 08 — Remove Nth Node From End of List (LeetCode 19)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/09_lista_encadeada/exercicio_08.py")
ListNode = sol.ListNode
remover_nesimo_do_fim = sol.remover_nesimo_do_fim

iniciar(
    arquivo_fonte="exercicios/09_lista_encadeada/exercicio_08.py",
    limite_ccn=9,
    metodos=["remover_nesimo_do_fim"],
    modo="fundamentos",
)


def construir(valores: list[int]):
    sentinela = ListNode()
    cauda = sentinela
    for valor in valores:
        cauda.next = ListNode(valor)
        cauda = cauda.next
    return sentinela.next


def para_valores(cabeca, limite: int = 100_000) -> list[int]:
    saida: list[int] = []
    atual = cabeca
    while atual is not None and len(saida) < limite:
        saida.append(atual.val)
        atual = atual.next
    return saida


resultado("lista vazia", [], para_valores(remover_nesimo_do_fim(None, 1)))
resultado("unico no removido", [], para_valores(remover_nesimo_do_fim(construir([1]), 1)))
resultado("dois nos remove cauda", [1], para_valores(remover_nesimo_do_fim(construir([1, 2]), 1)))
resultado("dois nos remove cabeca", [2], para_valores(remover_nesimo_do_fim(construir([1, 2]), 2)))
resultado(
    "exemplo leetcode remove penultimo",
    [1, 2, 3, 5],
    para_valores(remover_nesimo_do_fim(construir([1, 2, 3, 4, 5]), 2)),
)
resultado(
    "remove primeiro de cinco",
    [2, 3, 4, 5],
    para_valores(remover_nesimo_do_fim(construir([1, 2, 3, 4, 5]), 5)),
)
resultado(
    "remove ultimo de cinco",
    [1, 2, 3, 4],
    para_valores(remover_nesimo_do_fim(construir([1, 2, 3, 4, 5]), 1)),
)
resultado(
    "comprimento par remove meio",
    [10, 30, 40],
    para_valores(remover_nesimo_do_fim(construir([10, 20, 30, 40]), 3)),
)
resultado(
    "comprimento impar remove central",
    [10, 20, 40, 50],
    para_valores(remover_nesimo_do_fim(construir([10, 20, 30, 40, 50]), 3)),
)

escala("n=1000", 1_000, lambda: remover_nesimo_do_fim(construir(list(range(1_000))), 500))
escala("n=10000", 10_000, lambda: remover_nesimo_do_fim(construir(list(range(10_000))), 5_000))

finalizar()
