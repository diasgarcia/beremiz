"""Testes do Exercício 05 — Simetria Estrutural de Árvore Binária."""

from collections import deque

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/10_arvores/exercicio_05.py")
TreeNode = sol.TreeNode
arvore_simetrica = sol.arvore_simetrica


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


def montar_simetrica_profunda(profundidade: int):
    if profundidade <= 0:
        return None
    return TreeNode(
        profundidade,
        montar_simetrica_profunda(profundidade - 1),
        montar_simetrica_profunda(profundidade - 1),
    )


iniciar(
    arquivo_fonte="exercicios/10_arvores/exercicio_05.py",
    limite_ccn=8,
    metodos=["arvore_simetrica", "_espelhadas"],
    modo="fundamentos",
)

resultado("arvore vazia", True, arvore_simetrica(None))
resultado("apenas raiz", True, arvore_simetrica(TreeNode(1)))
resultado("um filho esquerdo apenas", False, arvore_simetrica(montar_arvore([1, 2])))
resultado("um filho direito apenas", False, arvore_simetrica(montar_arvore([1, None, 2])))
resultado("dois filhos iguais", True, arvore_simetrica(montar_arvore([1, 2, 2])))
resultado("dois filhos diferentes", False, arvore_simetrica(montar_arvore([1, 2, 3])))
resultado(
    "simetrica 3 niveis",
    True,
    arvore_simetrica(montar_arvore([1, 2, 2, 3, 4, 4, 3])),
)
resultado(
    "mesmos valores mas estrutura nao espelhada",
    False,
    arvore_simetrica(montar_arvore([1, 2, 2, None, 3, None, 3])),
)
resultado(
    "simetrica com nos de um unico filho espelhados",
    True,
    arvore_simetrica(montar_arvore([1, 2, 2, None, 3, 3, None])),
)
resultado(
    "valores negativos simetricos",
    True,
    arvore_simetrica(montar_arvore([0, -5, -5, -10, -1, -1, -10])),
)
resultado(
    "diferenca apenas na folha profunda",
    False,
    arvore_simetrica(montar_arvore([1, 2, 2, 3, 4, 4, 9])),
)
resultado(
    "arvore degenerada lista",
    False,
    arvore_simetrica(montar_arvore([1, 2, None, 3, None, 4])),
)

pequena = montar_simetrica_profunda(9)   # 511 nós
grande = montar_simetrica_profunda(12)   # 4095 nós
escala("n=511", 511, lambda: arvore_simetrica(pequena))
escala("n=4095", 4_095, lambda: arvore_simetrica(grande))

finalizar()
