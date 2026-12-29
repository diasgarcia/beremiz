"""Testes do Exercício 03 — Inserir Nó em Lista Encadeada Ordenada."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/09_lista_encadeada/exercicio_03.py")
ListNode = sol.ListNode
inserir_em_lista_ordenada = sol.inserir_em_lista_ordenada

iniciar(
    arquivo_fonte="exercicios/09_lista_encadeada/exercicio_03.py",
    limite_ccn=5,
    metodos=["inserir_em_lista_ordenada"],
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


resultado("lista vazia", [5], para_valores(inserir_em_lista_ordenada(None, 5)))
resultado("unico no insere antes", [1, 5], para_valores(inserir_em_lista_ordenada(construir([5]), 1)))
resultado("unico no insere depois", [5, 9], para_valores(inserir_em_lista_ordenada(construir([5]), 9)))
resultado("insercao antes da cabeca", [1, 2, 4, 6], para_valores(inserir_em_lista_ordenada(construir([2, 4, 6]), 1)))
resultado("insercao no meio", [2, 4, 5, 6], para_valores(inserir_em_lista_ordenada(construir([2, 4, 6]), 5)))
resultado("insercao na cauda", [2, 4, 6, 9], para_valores(inserir_em_lista_ordenada(construir([2, 4, 6]), 9)))
resultado("valor duplicado cabeca", [2, 2, 4, 6], para_valores(inserir_em_lista_ordenada(construir([2, 4, 6]), 2)))
resultado("valor duplicado meio", [2, 4, 4, 6], para_valores(inserir_em_lista_ordenada(construir([2, 4, 6]), 4)))
resultado("valores negativos", [-10, -5, -3, 0], para_valores(inserir_em_lista_ordenada(construir([-10, -3, 0]), -5)))

escala("n=1000", 1_000, lambda: inserir_em_lista_ordenada(construir(list(range(1_000))), 999))
escala("n=10000", 10_000, lambda: inserir_em_lista_ordenada(construir(list(range(10_000))), 9_999))

finalizar()
