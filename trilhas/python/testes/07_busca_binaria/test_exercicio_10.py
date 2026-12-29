"""Testes do Exercício 10 — Koko Eating Bananas (LeetCode 875)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/07_busca_binaria/exercicio_10.py")
min_eating_speed = sol.min_eating_speed

iniciar(
    arquivo_fonte="exercicios/07_busca_binaria/exercicio_10.py",
    limite_ccn=6,
    metodos=["min_eating_speed"],
    modo="fundamentos",
)

resultado("array vazio", 0, min_eating_speed([], 5))
resultado("unica pilha em 1 hora", 10, min_eating_speed([10], 1))
resultado("unica pilha com sobra de horas", 1, min_eating_speed([10], 100))
resultado("unica pilha divisao nao exata", 4, min_eating_speed([10], 3))
resultado("exemplo 1 do LeetCode", 4, min_eating_speed([3, 6, 7, 11], 8))
resultado("exemplo 2 do LeetCode", 30, min_eating_speed([30, 11, 23, 4, 20], 5))
resultado("exemplo 3 do LeetCode", 23, min_eating_speed([30, 11, 23, 4, 20], 6))
resultado("todas pilhas iguais", 5, min_eating_speed([10, 10, 10], 6))
resultado("dois elementos tempo minimo", 8, min_eating_speed([3, 8], 2))
resultado("pilha muito grande 10^9", 500_000_000, min_eating_speed([10**9], 2))
resultado("pilhas grandes com limite apertado", 10**9, min_eating_speed([10**9, 10**9], 2))

original = [3, 6, 7, 11]
resultado("entrada preservada", 4, min_eating_speed(original, 8))
resultado("lista original intacta", [3, 6, 7, 11], original)

pilhas_pequenas = [(i * 13) % 1_000 + 1 for i in range(500)]
pilhas_grandes = [(i * 13) % 1_000 + 1 for i in range(5_000)]
escala("n=500", 500, lambda: min_eating_speed(pilhas_pequenas, 2_000))
escala("n=5000", 5_000, lambda: min_eating_speed(pilhas_grandes, 20_000))

finalizar()
