"""Testes do Exercício 09 — Palíndromo em Lista Encadeada em Espaço O(1)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/09_lista_encadeada/exercicio_09.py")
ListNode = sol.ListNode
eh_palindromo_lista = sol.eh_palindromo_lista

iniciar(
    arquivo_fonte="exercicios/09_lista_encadeada/exercicio_09.py",
    limite_ccn=7,
    metodos=["eh_palindromo_lista", "_fim_primeira_metade", "_inverter"],
    modo="fundamentos",
)


def construir(valores: list[int]):
    sentinela = ListNode()
    cauda = sentinela
    for valor in valores:
        cauda.next = ListNode(valor)
        cauda = cauda.next
    return sentinela.next


def para_valores(cabeca, limite: int = 100_000) -> list[int]:
    saida: list[int] = []
    atual = cabeca
    while atual is not None and len(saida) < limite:
        saida.append(atual.val)
        atual = atual.next
    return saida


resultado("lista vazia", True, eh_palindromo_lista(None))
resultado("unico no", True, eh_palindromo_lista(construir([7])))
resultado("dois nos iguais", True, eh_palindromo_lista(construir([3, 3])))
resultado("dois nos diferentes", False, eh_palindromo_lista(construir([1, 2])))
resultado("tres nos palindromo", True, eh_palindromo_lista(construir([1, 2, 1])))
resultado("tres nos nao palindromo", False, eh_palindromo_lista(construir([1, 2, 3])))

cab_par = construir([1, 2, 2, 1])
resultado("comprimento par palindromo", True, eh_palindromo_lista(cab_par))
resultado("lista restaurada apos checagem", [1, 2, 2, 1], para_valores(cab_par))

cab_impar = construir([1, 2, 3, 2, 1])
resultado("comprimento impar palindromo", True, eh_palindromo_lista(cab_impar))
resultado("lista impar restaurada", [1, 2, 3, 2, 1], para_valores(cab_impar))

cab_falso = construir([1, 2, 3, 4, 2, 1])
resultado("diferenca no meio", False, eh_palindromo_lista(cab_falso))
resultado("lista falsa restaurada", [1, 2, 3, 4, 2, 1], para_valores(cab_falso))

lista_p = construir(list(range(500)) + list(range(499, -1, -1)))
lista_g = construir(list(range(5_000)) + list(range(4_999, -1, -1)))
escala("n=1000", 1_000, lambda: eh_palindromo_lista(lista_p))
escala("n=10000", 10_000, lambda: eh_palindromo_lista(lista_g))

finalizar()
