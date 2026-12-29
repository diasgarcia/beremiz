"""Testes do Exercício 08 — Search in Rotated Sorted Array (LeetCode 33)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/07_busca_binaria/exercicio_08.py")
search_rotated = sol.search_rotated

iniciar(
    arquivo_fonte="exercicios/07_busca_binaria/exercicio_08.py",
    limite_ccn=8,
    metodos=["search_rotated"],
    modo="fundamentos",
)

resultado("array vazio", -1, search_rotated([], 0))
resultado("unico elemento encontrado", 0, search_rotated([1], 1))
resultado("unico elemento ausente", -1, search_rotated([1], 0))
resultado("dois elementos rotacionados alvo no fim", 1, search_rotated([3, 1], 1))
resultado("dois elementos rotacionados alvo no inicio", 0, search_rotated([3, 1], 3))
resultado("dois elementos ausente", -1, search_rotated([3, 1], 2))
resultado("exemplo 1 do LeetCode", 4, search_rotated([4, 5, 6, 7, 0, 1, 2], 0))
resultado("exemplo 2 do LeetCode", -1, search_rotated([4, 5, 6, 7, 0, 1, 2], 3))
resultado("alvo na primeira posicao", 0, search_rotated([4, 5, 6, 7, 0, 1, 2], 4))
resultado("alvo na ultima posicao", 6, search_rotated([4, 5, 6, 7, 0, 1, 2], 2))
resultado("sem rotacao efetiva", 3, search_rotated([1, 2, 3, 4, 5], 4))
resultado("alvo menor que todos", -1, search_rotated([4, 5, 6, 7, 0, 1, 2], -5))
resultado("alvo maior que todos", -1, search_rotated([4, 5, 6, 7, 0, 1, 2], 99))
resultado("negativos e extremos", 2, search_rotated([50, 10**9, -(10**9), -10, 0], -(10**9)))

original = [4, 5, 6, 7, 0, 1, 2]
resultado("entrada preservada", 4, search_rotated(original, 0))
resultado("lista original intacta", [4, 5, 6, 7, 0, 1, 2], original)

arr_pequeno = list(range(800, 2_000)) + list(range(0, 800))
arr_grande = list(range(8_000, 20_000)) + list(range(0, 8_000))
escala("n=2000", 2_000, lambda: search_rotated(arr_pequeno, 799))
escala("n=20000", 20_000, lambda: search_rotated(arr_grande, 7_999))

finalizar()
