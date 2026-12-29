"""Testes do Exercício 08 — Diâmetro da Árvore Binária (Bottom-Up)."""

from collections import deque

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/10_arvores/exercicio_08.py")
TreeNode = sol.TreeNode
diametro_arvore = sol.diametro_arvore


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


def montar_cadeia(n: int):
    raiz = None
    for i in range(n):
        raiz = TreeNode(i, left=raiz)
    return raiz


iniciar(
    arquivo_fonte="exercicios/10_arvores/exercicio_08.py",
    limite_ccn=8,
    metodos=["diametro_arvore", "_altura_e_diametro"],
    modo="fundamentos",
)

resultado("arvore vazia", 0, diametro_arvore(None))
resultado("apenas raiz", 0, diametro_arvore(TreeNode(1)))
resultado("dois nos", 1, diametro_arvore(montar_arvore([1, 2])))
resultado("tres nos em V", 2, diametro_arvore(montar_arvore([1, 2, 3])))
resultado("exemplo classico 5 nos", 3, diametro_arvore(montar_arvore([1, 2, 3, 4, 5])))
resultado(
    "arvore perfeita 7 nos",
    4,
    diametro_arvore(montar_arvore([1, 2, 3, 4, 5, 6, 7])),
)

# Caso em que o maior caminho NÃO passa pela raiz:
# Raiz 1 -> left 2 -> left 3 (altura 3) e right 4 (altura 3), caminho dentro de 2 tem 6 arestas
sub_esq = TreeNode(3, left=TreeNode(5, left=TreeNode(7)))
sub_dir = TreeNode(4, right=TreeNode(6, right=TreeNode(8)))
nao_passa_raiz = TreeNode(1, left=TreeNode(2, left=sub_esq, right=sub_dir))
resultado("diametro nao passa pela raiz", 6, diametro_arvore(nao_passa_raiz))

resultado("desbalanceada 20 nos", 19, diametro_arvore(montar_cadeia(20)))
resultado(
    "valores negativos",
    3,
    diametro_arvore(montar_arvore([-10, -20, -30, -40, -50])),
)
resultado(
    "no com apenas um filho em cadeia curta",
    3,
    diametro_arvore(montar_arvore([1, None, 2, 3, None, None, 4])),
)

pequena = montar_arvore(list(range(500)))
grande = montar_arvore(list(range(5_000)))
escala("n=500", 500, lambda: diametro_arvore(pequena))
escala("n=5000", 5_000, lambda: diametro_arvore(grande))

finalizar()
