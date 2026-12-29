"""Testes do Exercício 04 — Boss LeetCode #226: Inverter Árvore Binária."""

from collections import deque

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/10_arvores/exercicio_04.py")
TreeNode = sol.TreeNode
inverter_arvore = sol.inverter_arvore


def montar_arvore(valores: list[int | None]):
    if not valores or valores[0] is None:
        return None
    raiz = TreeNode(valores[0])
    fila = deque([raiz])
    i = 1
    while fila and i < len(valores):
        atual = fila.popleft()
        if i < len(valores) and valores[i] is not None:
            atual.left = TreeNode(valores[i])
            fila.append(atual.left)
        i += 1
        if i < len(valores) and valores[i] is not None:
            atual.right = TreeNode(valores[i])
            fila.append(atual.right)
        i += 1
    return raiz


def serializar(raiz) -> list[int | None]:
    if raiz is None:
        return []
    saida: list[int | None] = []
    fila = deque([raiz])
    while fila:
        no = fila.popleft()
        if no is None:
            saida.append(None)
        else:
            saida.append(no.val)
            fila.append(no.left)
            fila.append(no.right)
    while saida and saida[-1] is None:
        saida.pop()
    return saida


iniciar(
    arquivo_fonte="exercicios/10_arvores/exercicio_04.py",
    limite_ccn=6,
    metodos=["inverter_arvore"],
    modo="fundamentos",
)

resultado("arvore vazia", [], serializar(inverter_arvore(None)))
resultado("apenas raiz", [1], serializar(inverter_arvore(TreeNode(1))))
resultado("tres nos", [2, 3, 1], serializar(inverter_arvore(montar_arvore([2, 1, 3]))))
resultado(
    "exemplo leetcode 226",
    [4, 7, 2, 9, 6, 3, 1],
    serializar(inverter_arvore(montar_arvore([4, 2, 7, 1, 3, 6, 9]))),
)
resultado(
    "no com apenas filho esquerdo",
    [1, None, 2],
    serializar(inverter_arvore(montar_arvore([1, 2]))),
)
resultado(
    "no com apenas filho direito",
    [1, 2],
    serializar(inverter_arvore(montar_arvore([1, None, 2]))),
)
resultado(
    "arvore assimetrica",
    [1, 3, 2, None, 5, None, 4],
    serializar(inverter_arvore(montar_arvore([1, 2, 3, 4, None, 5]))),
)
resultado(
    "valores negativos",
    [0, -1, -2, -5, -4, -3],
    serializar(inverter_arvore(montar_arvore([0, -2, -1, None, -3, -4, -5]))),
)
resultado(
    "desbalanceada esquerda vira direita",
    [1, None, 2, None, 3, None, 4],
    serializar(inverter_arvore(montar_arvore([1, 2, None, 3, None, 4]))),
)

arvore_dupla = montar_arvore([10, 20, 30, 40, 50, None, 60])
resultado(
    "dupla inversao restaura original",
    [10, 20, 30, 40, 50, None, 60],
    serializar(inverter_arvore(inverter_arvore(arvore_dupla))),
)

pequena = montar_arvore(list(range(500)))
grande = montar_arvore(list(range(5_000)))
escala("n=500", 500, lambda: inverter_arvore(pequena))
escala("n=5000", 5_000, lambda: inverter_arvore(grande))

finalizar()
