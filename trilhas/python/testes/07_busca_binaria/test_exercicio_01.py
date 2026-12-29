"""Testes do Exercício 01 — Binary Search (LeetCode 704)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/07_busca_binaria/exercicio_01.py")
search = sol.search

iniciar(
    arquivo_fonte="exercicios/07_busca_binaria/exercicio_01.py",
    limite_ccn=6,
    metodos=["search"],
    modo="fundamentos",
)

resultado("array vazio", -1, search([], 5))
resultado("unico elemento encontrado", 0, search([5], 5))
resultado("unico elemento ausente", -1, search([5], 3))
resultado("dois elementos alvo no inicio", 0, search([2, 8], 2))
resultado("dois elementos alvo no fim", 1, search([2, 8], 8))
resultado("dois elementos alvo ausente no meio", -1, search([2, 8], 5))
resultado("exemplo 1 do LeetCode", 4, search([-1, 0, 3, 5, 9, 12], 9))
resultado("exemplo 2 do LeetCode", -1, search([-1, 0, 3, 5, 9, 12], 2))
resultado("alvo menor que todos", -1, search([10, 20, 30, 40], 1))
resultado("alvo maior que todos", -1, search([10, 20, 30, 40], 99))
resultado("alvo na primeira posicao", 0, search([10, 20, 30, 40], 10))
resultado("alvo na ultima posicao", 3, search([10, 20, 30, 40], 40))
resultado("valores grandes extremos", 2, search([-(10**9), 0, 10**9], 10**9))

original = [-1, 0, 3, 5, 9, 12]
resultado("entrada preservada", 4, search(original, 9))
resultado("lista original intacta", [-1, 0, 3, 5, 9, 12], original)

arr_pequeno = list(range(0, 4_000, 2))
arr_grande = list(range(0, 40_000, 2))
escala("n=2000", 2_000, lambda: search(arr_pequeno, 3_998))
escala("n=20000", 20_000, lambda: search(arr_grande, 39_998))

finalizar()
