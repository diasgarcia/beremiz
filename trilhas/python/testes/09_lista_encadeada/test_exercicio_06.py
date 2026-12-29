"""Testes do Exercício 06 — Encontrar o Nó do Meio (Lento e Rápido)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/09_lista_encadeada/exercicio_06.py")
ListNode = sol.ListNode
encontrar_no_do_meio = sol.encontrar_no_do_meio

iniciar(
    arquivo_fonte="exercicios/09_lista_encadeada/exercicio_06.py",
    limite_ccn=5,
    metodos=["encontrar_no_do_meio"],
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


resultado("lista vazia", None, encontrar_no_do_meio(None))

cab1, nos1 = construir([10])
resultado("unico no", True, encontrar_no_do_meio(cab1) is nos1[0])

cab2, nos2 = construir([1, 2])
resultado("dois nos retorna segundo", True, encontrar_no_do_meio(cab2) is nos2[1])

cab3, nos3 = construir([1, 2, 3])
resultado("tres nos retorna central", True, encontrar_no_do_meio(cab3) is nos3[1])

cab4, nos4 = construir([1, 2, 3, 4])
resultado("quatro nos par retorna terceiro", True, encontrar_no_do_meio(cab4) is nos4[2])

cab5, nos5 = construir([1, 2, 3, 4, 5])
meio5 = encontrar_no_do_meio(cab5)
resultado("cinco nos valor", 3, meio5.val if meio5 else None)
resultado("cinco nos identidade", True, meio5 is nos5[2])

cab6, nos6 = construir([1, 2, 3, 4, 5, 6])
meio6 = encontrar_no_do_meio(cab6)
resultado("seis nos valor", 4, meio6.val if meio6 else None)
resultado("seis nos identidade", True, meio6 is nos6[3])

cab_dup, nos_dup = construir([7, 7, 7, 7, 7])
resultado("valores duplicados retorna no exato", True, encontrar_no_do_meio(cab_dup) is nos_dup[2])

lista_p, _ = construir(list(range(1_000)))
lista_g, _ = construir(list(range(10_000)))
escala("n=1000", 1_000, lambda: encontrar_no_do_meio(lista_p))
escala("n=10000", 10_000, lambda: encontrar_no_do_meio(lista_g))

finalizar()
