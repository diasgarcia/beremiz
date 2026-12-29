"""Testes do Exercício 04 — Reverse Linked List (LeetCode 206)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/09_lista_encadeada/exercicio_04.py")
ListNode = sol.ListNode
inverter_lista = sol.inverter_lista

iniciar(
    arquivo_fonte="exercicios/09_lista_encadeada/exercicio_04.py",
    limite_ccn=4,
    metodos=["inverter_lista"],
    modo="fundamentos",
)


def construir(valores: list[int]):
    sentinela = ListNode()
    cauda = sentinela
    nos = []
    for valor in valores:
        no = ListNode(valor)
        nos.append(no)
        cauda.next = no
        cauda = no
    return sentinela.next, nos


def para_valores(cabeca, limite: int = 100_000) -> list[int]:
    saida: list[int] = []
    atual = cabeca
    while atual is not None and len(saida) < limite:
        saida.append(atual.val)
        atual = atual.next
    return saida


resultado("lista vazia", [], para_valores(inverter_lista(None)))

cab1, nos1 = construir([42])
inv1 = inverter_lista(cab1)
resultado("unico no valor", [42], para_valores(inv1))
resultado("unico no identidade", True, inv1 is nos1[0])

cab2, nos2 = construir([1, 2])
inv2 = inverter_lista(cab2)
resultado("dois nos valores", [2, 1], para_valores(inv2))
resultado("dois nos identidade", True, inv2 is nos2[1] and inv2.next is nos2[0] and nos2[0].next is None)

cab5, nos5 = construir([1, 2, 3, 4, 5])
inv5 = inverter_lista(cab5)
resultado("cinco nos leetcode", [5, 4, 3, 2, 1], para_valores(inv5))
resultado("nova cabeca e antiga cauda", True, inv5 is nos5[-1])
resultado("antiga cabeca agora e cauda", True, nos5[0].next is None)

cab_par, _ = construir([10, 20, 30, 40])
resultado("comprimento par", [40, 30, 20, 10], para_valores(inverter_lista(cab_par)))

cab_neg, _ = construir([-3, 0, -3, 7])
resultado("duplicados e negativos", [7, -3, 0, -3], para_valores(inverter_lista(cab_neg)))

escala("n=1000", 1_000, lambda: inverter_lista(construir(list(range(1_000)))[0]))
escala("n=10000", 10_000, lambda: inverter_lista(construir(list(range(10_000)))[0]))

finalizar()
