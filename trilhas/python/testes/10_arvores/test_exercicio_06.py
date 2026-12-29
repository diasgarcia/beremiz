"""Testes do Exercício 06 — Boss LeetCode #102: Percurso por Níveis (BFS)."""

from collections import deque

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/10_arvores/exercicio_06.py")
TreeNode = sol.TreeNode
percurso_por_niveis = sol.percurso_por_niveis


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


iniciar(
    arquivo_fonte="exercicios/10_arvores/exercicio_06.py",
    limite_ccn=8,
    metodos=["percurso_por_niveis", "_processar_nivel"],
    modo="fundamentos",
)

resultado("arvore vazia", [], percurso_por_niveis(None))
resultado("apenas raiz", [[1]], percurso_por_niveis(TreeNode(1)))
resultado(
    "exemplo leetcode 102",
    [[3], [9, 20], [15, 7]],
    percurso_por_niveis(montar_arvore([3, 9, 20, None, None, 15, 7])),
)
resultado(
    "arvore perfeita 7 nos",
    [[1], [2, 3], [4, 5, 6, 7]],
    percurso_por_niveis(montar_arvore([1, 2, 3, 4, 5, 6, 7])),
)
resultado(
    "no com apenas filho esquerdo",
    [[10], [20]],
    percurso_por_niveis(montar_arvore([10, 20])),
)
resultado(
    "no com apenas filho direito",
    [[10], [30]],
    percurso_por_niveis(montar_arvore([10, None, 30])),
)
resultado(
    "desbalanceada lista direita",
    [[1], [2], [3], [4]],
    percurso_por_niveis(montar_arvore([1, None, 2, None, 3, None, 4])),
)
resultado(
    "desbalanceada lista esquerda",
    [[1], [2], [3], [4]],
    percurso_por_niveis(montar_arvore([1, 2, None, 3, None, 4])),
)
resultado(
    "valores negativos e zeros",
    [[0], [-10, -5], [-20, -1]],
    percurso_por_niveis(montar_arvore([0, -10, -5, -20, None, None, -1])),
)
resultado(
    "zig zag com um filho por nivel",
    [[1], [2], [3], [4]],
    percurso_por_niveis(montar_arvore([1, 2, None, None, 3, 4])),
)

pequena = montar_arvore(list(range(500)))
grande = montar_arvore(list(range(5_000)))
escala("n=500", 500, lambda: percurso_por_niveis(pequena))
escala("n=5000", 5_000, lambda: percurso_por_niveis(grande))

finalizar()
