"""Testes do Exercício 03 — Search Insert Position (LeetCode 35)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/07_busca_binaria/exercicio_03.py")
search_insert = sol.search_insert

iniciar(
    arquivo_fonte="exercicios/07_busca_binaria/exercicio_03.py",
    limite_ccn=6,
    metodos=["search_insert"],
    modo="fundamentos",
)

resultado("array vazio", 0, search_insert([], 5))
resultado("unico elemento igual", 0, search_insert([5], 5))
resultado("unico elemento alvo menor", 0, search_insert([5], 2))
resultado("unico elemento alvo maior", 1, search_insert([5], 7))
resultado("dois elementos alvo no meio", 1, search_insert([1, 4], 3))
resultado("exemplo 1 do LeetCode", 2, search_insert([1, 3, 5, 6], 5))
resultado("exemplo 2 do LeetCode", 1, search_insert([1, 3, 5, 6], 2))
resultado("exemplo 3 do LeetCode", 4, search_insert([1, 3, 5, 6], 7))
resultado("alvo menor que todos", 0, search_insert([1, 3, 5, 6], 0))
resultado("alvo na primeira posicao", 0, search_insert([1, 3, 5, 6], 1))
resultado("alvo na ultima posicao", 3, search_insert([1, 3, 5, 6], 6))
resultado("negativos e extremos", 1, search_insert([-(10**9), 10**9], 0))

original = [1, 3, 5, 6]
resultado("entrada preservada", 1, search_insert(original, 2))
resultado("lista original intacta", [1, 3, 5, 6], original)

arr_pequeno = list(range(0, 4_000, 2))
arr_grande = list(range(0, 40_000, 2))
escala("n=2000", 2_000, lambda: search_insert(arr_pequeno, 3_999))
escala("n=20000", 20_000, lambda: search_insert(arr_grande, 39_999))

finalizar()
