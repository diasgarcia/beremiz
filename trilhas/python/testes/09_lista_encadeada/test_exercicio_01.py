"""Testes do Exercício 01 — Percurso Seguro: Contar e Somar Nós."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/09_lista_encadeada/exercicio_01.py")
ListNode = sol.ListNode
contar_e_somar_nos = sol.contar_e_somar_nos

iniciar(
    arquivo_fonte="exercicios/09_lista_encadeada/exercicio_01.py",
    limite_ccn=4,
    metodos=["contar_e_somar_nos"],
    modo="fundamentos",
)


def construir(valores: list[int]):
    sentinela = ListNode()
    cauda = sentinela
    for valor in valores:
        cauda.next = ListNode(valor)
        cauda = cauda.next
    return sentinela.next


resultado("lista vazia", (0, 0), contar_e_somar_nos(None))
resultado("unico no positivo", (1, 7), contar_e_somar_nos(construir([7])))
resultado("unico no negativo", (1, -42), contar_e_somar_nos(construir([-42])))
resultado("unico no zero", (1, 0), contar_e_somar_nos(construir([0])))
resultado("dois nos", (2, 15), contar_e_somar_nos(construir([10, 5])))
resultado("tres nos crescentes", (3, 60), contar_e_somar_nos(construir([10, 20, 30])))
resultado("negativos e zero se anulam", (3, 0), contar_e_somar_nos(construir([-5, 0, 5])))
resultado("todos negativos", (4, -10), contar_e_somar_nos(construir([-1, -2, -3, -4])))
resultado("valores duplicados", (5, 25), contar_e_somar_nos(construir([5, 5, 5, 5, 5])))
resultado("valores grandes", (3, 3_000_000), contar_e_somar_nos(construir([1_000_000, 1_000_000, 1_000_000])))

lista_p = construir(list(range(1_000)))
lista_g = construir(list(range(10_000)))
escala("n=1000", 1_000, lambda: contar_e_somar_nos(lista_p))
escala("n=10000", 10_000, lambda: contar_e_somar_nos(lista_g))

finalizar()
