"""Testes do Exercício 01 — Três Ordens do Percurso DFS."""

from collections import deque

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/10_arvores/exercicio_01.py")
TreeNode = sol.TreeNode
percursos_dfs = sol.percursos_dfs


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


def montar_balanceada(n: int):
    if n <= 0:
        return None
    return montar_arvore(list(range(1, n + 1)))


def montar_lista_esquerda(valores: list[int]):
    raiz = None
    for valor in reversed(valores):
        raiz = TreeNode(valor, left=raiz)
    return raiz


def montar_lista_direita(valores: list[int]):
    raiz = None
    for valor in reversed(valores):
        raiz = TreeNode(valor, right=raiz)
    return raiz


iniciar(
    arquivo_fonte="exercicios/10_arvores/exercicio_01.py",
    limite_ccn=8,
    metodos=["percursos_dfs", "_em_ordem_iterativo", "_pre_e_pos_ordem"],
    modo="fundamentos",
)

resultado("arvore vazia", {"pre": [], "em": [], "pos": []}, percursos_dfs(None))
resultado("apenas raiz", {"pre": [7], "em": [7], "pos": [7]}, percursos_dfs(TreeNode(7)))
resultado(
    "raiz com filho esquerdo",
    {"pre": [1, 2], "em": [2, 1], "pos": [2, 1]},
    percursos_dfs(montar_arvore([1, 2])),
)
resultado(
    "raiz com filho direito",
    {"pre": [1, 3], "em": [1, 3], "pos": [3, 1]},
    percursos_dfs(montar_arvore([1, None, 3])),
)
resultado(
    "arvore completa 3 nos",
    {"pre": [1, 2, 3], "em": [2, 1, 3], "pos": [2, 3, 1]},
    percursos_dfs(montar_arvore([1, 2, 3])),
)
resultado(
    "arvore exemplo 5 nos",
    {"pre": [1, 2, 4, 5, 3], "em": [4, 2, 5, 1, 3], "pos": [4, 5, 2, 3, 1]},
    percursos_dfs(montar_arvore([1, 2, 3, 4, 5])),
)
resultado(
    "desbalanceada esquerda",
    {"pre": [1, 2, 3, 4], "em": [4, 3, 2, 1], "pos": [4, 3, 2, 1]},
    percursos_dfs(montar_lista_esquerda([1, 2, 3, 4])),
)
resultado(
    "desbalanceada direita",
    {"pre": [1, 2, 3, 4], "em": [1, 2, 3, 4], "pos": [4, 3, 2, 1]},
    percursos_dfs(montar_lista_direita([1, 2, 3, 4])),
)
resultado(
    "valores negativos e zeros",
    {"pre": [0, -5, -10, -2, 8], "em": [-10, -5, -2, 0, 8], "pos": [-10, -2, -5, 8, 0]},
    percursos_dfs(montar_arvore([0, -5, 8, -10, -2])),
)
resultado(
    "nos com um unico filho alternado",
    {"pre": [10, 20, 30, 40], "em": [20, 40, 30, 10], "pos": [40, 30, 20, 10]},
    percursos_dfs(montar_arvore([10, 20, None, None, 30, 40])),
)
resultado(
    "arvore perfeita 7 nos",
    {
        "pre": [4, 2, 1, 3, 6, 5, 7],
        "em": [1, 2, 3, 4, 5, 6, 7],
        "pos": [1, 3, 2, 5, 7, 6, 4],
    },
    percursos_dfs(montar_arvore([4, 2, 6, 1, 3, 5, 7])),
)

pequena = montar_balanceada(500)
grande = montar_balanceada(5_000)
escala("n=500", 500, lambda: percursos_dfs(pequena))
escala("n=5000", 5_000, lambda: percursos_dfs(grande))

finalizar()
