"""Testes do Exercício 09 — Menor Ancestral Comum (LCA)."""

from collections import deque

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/10_arvores/exercicio_09.py")
TreeNode = sol.TreeNode
menor_ancestral_comum = sol.menor_ancestral_comum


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
    arquivo_fonte="exercicios/10_arvores/exercicio_09.py",
    limite_ccn=8,
    metodos=["menor_ancestral_comum", "_buscar_lca"],
    modo="fundamentos",
)

resultado("arvore vazia", None, menor_ancestral_comum(None, 1, 2))
resultado("apenas raiz igual p e q", 7, menor_ancestral_comum(TreeNode(7), 7, 7))

arvore_classica = montar_arvore([3, 5, 1, 6, 2, 0, 8, None, None, 7, 4])
resultado("lados opostos da raiz", 3, menor_ancestral_comum(arvore_classica, 5, 1))
resultado("um no e ancestral do outro", 5, menor_ancestral_comum(arvore_classica, 5, 4))
resultado("ancestral na subarvore esquerda", 5, menor_ancestral_comum(arvore_classica, 6, 4))
resultado("folhas irmas profundas", 2, menor_ancestral_comum(arvore_classica, 7, 4))
resultado("subarvore direita", 1, menor_ancestral_comum(arvore_classica, 0, 8))
resultado("folhas de lados opostos", 3, menor_ancestral_comum(arvore_classica, 7, 8))

arvore_negativa = montar_arvore([-10, -20, -30, -40, -50])
resultado("valores negativos", -20, menor_ancestral_comum(arvore_negativa, -40, -50))

cadeia = montar_arvore([10, 20, None, 30, None, 40])
resultado("arvore desbalanceada cadeia", 20, menor_ancestral_comum(cadeia, 20, 40))

um_filho = montar_arvore([1, None, 2, 3, None, None, 4])
resultado("nos com apenas um filho", 2, menor_ancestral_comum(um_filho, 2, 4))

pequena = montar_arvore(list(range(1, 501)))
grande = montar_arvore(list(range(1, 5_001)))
escala("n=500", 500, lambda: menor_ancestral_comum(pequena, 400, 499))
escala("n=5000", 5_000, lambda: menor_ancestral_comum(grande, 4_000, 4_999))

finalizar()
