"""Testes do Exercício 05 — Find First and Last Position of Element in Sorted Array (LeetCode 34)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/07_busca_binaria/exercicio_05.py")
search_range = sol.search_range

iniciar(
    arquivo_fonte="exercicios/07_busca_binaria/exercicio_05.py",
    limite_ccn=6,
    metodos=["search_range"],
    modo="fundamentos",
)

resultado("array vazio", [-1, -1], search_range([], 0))
resultado("unico elemento encontrado", [0, 0], search_range([5], 5))
resultado("unico elemento ausente", [-1, -1], search_range([5], 3))
resultado("dois elementos iguais", [0, 1], search_range([4, 4], 4))
resultado("dois elementos alvo no inicio", [0, 0], search_range([4, 9], 4))
resultado("dois elementos alvo no fim", [1, 1], search_range([4, 9], 9))
resultado("exemplo 1 do LeetCode", [3, 4], search_range([5, 7, 7, 8, 8, 10], 8))
resultado("exemplo 2 do LeetCode", [-1, -1], search_range([5, 7, 7, 8, 8, 10], 6))
resultado("todos iguais ao alvo", [0, 3], search_range([2, 2, 2, 2], 2))
resultado("alvo menor que todos", [-1, -1], search_range([2, 2, 3, 5], 1))
resultado("alvo maior que todos", [-1, -1], search_range([2, 2, 3, 5], 9))
resultado("alvo na primeira posicao", [0, 1], search_range([-5, -5, 0, 1], -5))
resultado("alvo na ultima posicao", [3, 4], search_range([-5, 0, 1, 10**9, 10**9], 10**9))

original = [5, 7, 7, 8, 8, 10]
resultado("entrada preservada", [3, 4], search_range(original, 8))
resultado("lista original intacta", [5, 7, 7, 8, 8, 10], original)

arr_pequeno = [i // 5 for i in range(2_000)]
arr_grande = [i // 5 for i in range(20_000)]
escala("n=2000", 2_000, lambda: search_range(arr_pequeno, 250))
escala("n=20000", 20_000, lambda: search_range(arr_grande, 2_500))

finalizar()
