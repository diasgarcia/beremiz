"""Testes do Exercício 03 — Boss LeetCode #104: Profundidade Máxima de Árvore Binária."""

from collections import deque

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/10_arvores/exercicio_03.py")
TreeNode = sol.TreeNode
profundidade_maxima = sol.profundidade_maxima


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


def montar_cadeia(n: int, esquerda: bool = True):
    raiz = None
    for i in range(n):
        if esquerda:
            raiz = TreeNode(i, left=raiz)
        else:
            raiz = TreeNode(i, right=raiz)
    return raiz


iniciar(
    arquivo_fonte="exercicios/10_arvores/exercicio_03.py",
    limite_ccn=6,
    metodos=["profundidade_maxima"],
    modo="fundamentos",
)

resultado("arvore vazia", 0, profundidade_maxima(None))
resultado("apenas raiz", 1, profundidade_maxima(TreeNode(42)))
resultado("raiz com um filho direito", 2, profundidade_maxima(montar_arvore([1, None, 2])))
resultado("raiz com um filho esquerdo", 2, profundidade_maxima(montar_arvore([1, 2])))
resultado(
    "exemplo leetcode 104",
    3,
    profundidade_maxima(montar_arvore([3, 9, 20, None, None, 15, 7])),
)
resultado(
    "arvore perfeita 7 nos",
    3,
    profundidade_maxima(montar_arvore([1, 2, 3, 4, 5, 6, 7])),
)
resultado(
    "subarvore esquerda bem mais profunda",
    5,
    profundidade_maxima(montar_arvore([1, 2, 3, 4, None, None, None, 5, None, 6])),
)
resultado("valores negativos", 3, profundidade_maxima(montar_arvore([-1, -2, -3, -4])))
resultado("desbalanceada esquerda 50 nos", 50, profundidade_maxima(montar_cadeia(50, True)))
resultado("desbalanceada direita 50 nos", 50, profundidade_maxima(montar_cadeia(50, False)))

pequena = montar_arvore(list(range(500)))
grande = montar_arvore(list(range(5_000)))
escala("n=500", 500, lambda: profundidade_maxima(pequena))
escala("n=5000", 5_000, lambda: profundidade_maxima(grande))

finalizar()
