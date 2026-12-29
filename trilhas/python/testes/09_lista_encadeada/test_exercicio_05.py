"""Testes do Exercício 05 — Merge Two Sorted Lists (LeetCode 21)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/09_lista_encadeada/exercicio_05.py")
ListNode = sol.ListNode
mesclar_listas_ordenadas = sol.mesclar_listas_ordenadas

iniciar(
    arquivo_fonte="exercicios/09_lista_encadeada/exercicio_05.py",
    limite_ccn=7,
    metodos=["mesclar_listas_ordenadas"],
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


def para_valores_e_ids(cabeca, limite: int = 100_000):
    valores: list[int] = []
    ids: list[int] = []
    atual = cabeca
    while atual is not None and len(valores) < limite:
        valores.append(atual.val)
        ids.append(id(atual))
        atual = atual.next
    return valores, ids


resultado("ambas vazias", [], para_valores_e_ids(mesclar_listas_ordenadas(None, None))[0])
resultado("primeira vazia", [0], para_valores_e_ids(mesclar_listas_ordenadas(None, construir([0])[0]))[0])
resultado("segunda vazia", [3, 5], para_valores_e_ids(mesclar_listas_ordenadas(construir([3, 5])[0], None))[0])

l1, n1 = construir([1, 2, 4])
l2, n2 = construir([1, 3, 4])
vals, ids = para_valores_e_ids(mesclar_listas_ordenadas(l1, l2))
resultado("exemplo leetcode", [1, 1, 2, 3, 4, 4], vals)
resultado("preserva todos nos originais", {id(x) for x in n1 + n2}, set(ids))

resultado(
    "tamanhos diferentes",
    [1, 2, 3, 4, 5],
    para_valores_e_ids(mesclar_listas_ordenadas(construir([1, 5])[0], construir([2, 3, 4])[0]))[0],
)
resultado(
    "blocos disjuntos",
    [1, 2, 10, 20],
    para_valores_e_ids(mesclar_listas_ordenadas(construir([10, 20])[0], construir([1, 2])[0]))[0],
)
resultado(
    "valores negativos",
    [-10, -5, -5, 0, 3],
    para_valores_e_ids(mesclar_listas_ordenadas(construir([-10, -5, 3])[0], construir([-5, 0])[0]))[0],
)
resultado(
    "unicos nos",
    [2, 7],
    para_valores_e_ids(mesclar_listas_ordenadas(construir([7])[0], construir([2])[0]))[0],
)

escala(
    "n=1000",
    1_000,
    lambda: mesclar_listas_ordenadas(construir(list(range(0, 1_000, 2)))[0], construir(list(range(1, 1_000, 2)))[0]),
)
escala(
    "n=10000",
    10_000,
    lambda: mesclar_listas_ordenadas(construir(list(range(0, 10_000, 2)))[0], construir(list(range(1, 10_000, 2)))[0]),
)

finalizar()
