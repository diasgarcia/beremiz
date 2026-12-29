"""Testes do Exercício 07 — Boss LeetCode #98: Validar Árvore Binária de Busca (BST)."""

from collections import deque

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/10_arvores/exercicio_07.py")
TreeNode = sol.TreeNode
validar_bst = sol.validar_bst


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


def montar_bst_balanceada(inicio: int, fim: int):
    if inicio > fim:
        return None
    meio = (inicio + fim) // 2
    return TreeNode(
        meio,
        montar_bst_balanceada(inicio, meio - 1),
        montar_bst_balanceada(meio + 1, fim),
    )


iniciar(
    arquivo_fonte="exercicios/10_arvores/exercicio_07.py",
    limite_ccn=10,
    metodos=["validar_bst", "_dentro_dos_limites"],
    modo="fundamentos",
)

resultado("arvore vazia", True, validar_bst(None))
resultado("apenas raiz", True, validar_bst(TreeNode(0)))
resultado("apenas raiz negativa extrema", True, validar_bst(TreeNode(-(2**31))))
resultado("bst simples valida", True, validar_bst(montar_arvore([2, 1, 3])))
resultado(
    "exemplo leetcode 98 invalida",
    False,
    validar_bst(montar_arvore([5, 1, 4, None, None, 3, 6])),
)
resultado(
    "violacao bst em neto direito",
    False,
    validar_bst(montar_arvore([10, 5, 15, None, None, 6, 20])),
)
resultado(
    "violacao bst em neto esquerdo",
    False,
    validar_bst(montar_arvore([10, 5, 15, 2, 12])),
)
resultado(
    "valores duplicados raiz e filho",
    False,
    validar_bst(montar_arvore([2, 2, 2])),
)
resultado(
    "valores duplicados em neto",
    False,
    validar_bst(montar_arvore([10, 5, 15, None, 10])),
)
resultado(
    "bst valida com valores negativos",
    True,
    validar_bst(montar_arvore([-10, -20, -5, -30, -15, -8, -1])),
)
resultado(
    "desbalanceada crescente valida",
    True,
    validar_bst(montar_arvore([1, None, 2, None, 3, None, 4])),
)
resultado(
    "desbalanceada com um filho invalida",
    False,
    validar_bst(montar_arvore([1, None, 3, 0])),
)
resultado(
    "bst valida 7 nos",
    True,
    validar_bst(montar_arvore([4, 2, 6, 1, 3, 5, 7])),
)

pequena = montar_bst_balanceada(1, 500)
grande = montar_bst_balanceada(1, 5_000)
escala("n=500", 500, lambda: validar_bst(pequena))
escala("n=5000", 5_000, lambda: validar_bst(grande))

finalizar()
