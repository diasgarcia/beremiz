"""Testes do Exercício 02 — Soma de Caminho da Raiz até uma Folha."""

from collections import deque

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/10_arvores/exercicio_02.py")
TreeNode = sol.TreeNode
tem_soma_caminho = sol.tem_soma_caminho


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
    return montar_arvore([1] * n)


def montar_cadeia(valores: list[int]):
    raiz = None
    for valor in reversed(valores):
        raiz = TreeNode(valor, right=raiz)
    return raiz


iniciar(
    arquivo_fonte="exercicios/10_arvores/exercicio_02.py",
    limite_ccn=8,
    metodos=["tem_soma_caminho"],
    modo="fundamentos",
)

resultado("arvore vazia alvo zero", False, tem_soma_caminho(None, 0))
resultado("arvore vazia alvo positivo", False, tem_soma_caminho(None, 5))
resultado("apenas raiz igual alvo", True, tem_soma_caminho(TreeNode(5), 5))
resultado("apenas raiz diferente alvo", False, tem_soma_caminho(TreeNode(5), 3))
resultado(
    "no com apenas um filho nao e folha",
    False,
    tem_soma_caminho(montar_arvore([1, 2]), 1),
)
resultado(
    "no com apenas filho direito soma na folha",
    True,
    tem_soma_caminho(montar_arvore([1, None, 2]), 3),
)
resultado(
    "caminho classico existe",
    True,
    tem_soma_caminho(montar_arvore([5, 4, 8, 11, None, 13, 4, 7, 2, None, None, None, 1]), 22),
)
resultado(
    "caminho classico inexistente",
    False,
    tem_soma_caminho(montar_arvore([5, 4, 8, 11, None, 13, 4, 7, 2, None, None, None, 1]), 28),
)
resultado(
    "valores negativos que cancelam",
    True,
    tem_soma_caminho(montar_arvore([-2, None, -3]), -5),
)
resultado(
    "valores positivos e negativos soma zero",
    True,
    tem_soma_caminho(montar_arvore([1, -2, -3, 1, 3, -2, None, -1]), -1),
)
resultado(
    "arvore degenerada lista soma exata",
    True,
    tem_soma_caminho(montar_cadeia([1, 2, 3, 4, 5]), 15),
)
resultado(
    "arvore degenerada lista soma parcial invalida",
    False,
    tem_soma_caminho(montar_cadeia([1, 2, 3, 4, 5]), 6),
)

pequena = montar_balanceada(500)
grande = montar_balanceada(5_000)
escala("n=500", 500, lambda: tem_soma_caminho(pequena, 999_999))
escala("n=5000", 5_000, lambda: tem_soma_caminho(grande, 999_999))

finalizar()
