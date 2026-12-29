"""Testes do Exercício 07 — Linked List Cycle (LeetCode 141)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/09_lista_encadeada/exercicio_07.py")
ListNode = sol.ListNode
possui_ciclo = sol.possui_ciclo

iniciar(
    arquivo_fonte="exercicios/09_lista_encadeada/exercicio_07.py",
    limite_ccn=6,
    metodos=["possui_ciclo"],
    modo="fundamentos",
)


def construir_com_ciclo(valores: list[int], pos_ciclo: int = -1):
    if not valores:
        return None
    nos = [ListNode(v) for v in valores]
    for i in range(len(nos) - 1):
        nos[i].next = nos[i + 1]
    if 0 <= pos_ciclo < len(nos):
        nos[-1].next = nos[pos_ciclo]
    return nos[0]


resultado("lista vazia", False, possui_ciclo(None))
resultado("unico no sem ciclo", False, possui_ciclo(construir_com_ciclo([1], -1)))
resultado("unico no com auto-ciclo", True, possui_ciclo(construir_com_ciclo([1], 0)))
resultado("dois nos sem ciclo", False, possui_ciclo(construir_com_ciclo([1, 2], -1)))
resultado("dois nos com ciclo na cabeca", True, possui_ciclo(construir_com_ciclo([1, 2], 0)))
resultado("dois nos com auto-ciclo na cauda", True, possui_ciclo(construir_com_ciclo([1, 2], 1)))
resultado("exemplo leetcode ciclo no indice 1", True, possui_ciclo(construir_com_ciclo([3, 2, 0, -4], 1)))
resultado("ciclo longo voltando a cabeca", True, possui_ciclo(construir_com_ciclo([1, 2, 3, 4, 5, 6], 0)))
resultado("ciclo no meio comprimento impar", True, possui_ciclo(construir_com_ciclo([1, 2, 3, 4, 5], 2)))
resultado("valores iguais sem ciclo", False, possui_ciclo(construir_com_ciclo([5, 5, 5, 5, 5], -1)))

lista_p = construir_com_ciclo(list(range(1_000)), -1)
lista_g = construir_com_ciclo(list(range(10_000)), -1)
escala("n=1000", 1_000, lambda: possui_ciclo(lista_p))
escala("n=10000", 10_000, lambda: possui_ciclo(lista_g))

finalizar()
