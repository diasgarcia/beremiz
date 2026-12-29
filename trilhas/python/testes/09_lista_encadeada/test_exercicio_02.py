"""Testes do Exercício 02 — Remover Todos os Nós com Valor Alvo (Sentinela)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/09_lista_encadeada/exercicio_02.py")
ListNode = sol.ListNode
remover_todos_com_valor = sol.remover_todos_com_valor

iniciar(
    arquivo_fonte="exercicios/09_lista_encadeada/exercicio_02.py",
    limite_ccn=5,
    metodos=["remover_todos_com_valor"],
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


resultado("lista vazia", [], para_valores(remover_todos_com_valor(None, 5)))
resultado("unico no removido", [], para_valores(remover_todos_com_valor(construir([5]), 5)))
resultado("unico no mantido", [5], para_valores(remover_todos_com_valor(construir([5]), 9)))
resultado("remocao da cabeca", [2, 3], para_valores(remover_todos_com_valor(construir([1, 2, 3]), 1)))
resultado("remocao da cauda", [1, 2], para_valores(remover_todos_com_valor(construir([1, 2, 3]), 3)))
resultado(
    "remocao meio e cauda",
    [1, 2, 3, 4, 5],
    para_valores(remover_todos_com_valor(construir([1, 2, 6, 3, 4, 5, 6]), 6)),
)
resultado("todos iguais removidos", [], para_valores(remover_todos_com_valor(construir([7, 7, 7, 7]), 7)))
resultado(
    "duplicados consecutivos no meio",
    [1, 4],
    para_valores(remover_todos_com_valor(construir([1, 2, 2, 2, 4]), 2)),
)
resultado(
    "alvo ausente mantem tudo",
    [10, 20, 30],
    para_valores(remover_todos_com_valor(construir([10, 20, 30]), 99)),
)

no_mantido = ListNode(20)
cab = ListNode(10, no_mantido)
nova_cab = remover_todos_com_valor(cab, 10)
resultado("reutiliza no original", True, nova_cab is no_mantido)

escala("n=1000", 1_000, lambda: remover_todos_com_valor(construir([i % 5 for i in range(1_000)]), 2))
escala("n=10000", 10_000, lambda: remover_todos_com_valor(construir([i % 5 for i in range(10_000)]), 2))

finalizar()
