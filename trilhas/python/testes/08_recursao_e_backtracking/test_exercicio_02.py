"""Testes do Exercício 02 — Fibonacci Number (LeetCode 509)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/08_recursao_e_backtracking/exercicio_02.py")
fibonacci = sol.fibonacci

iniciar(
    arquivo_fonte="exercicios/08_recursao_e_backtracking/exercicio_02.py",
    limite_ccn=4,
    metodos=["fibonacci"],
    modo="fundamentos",
)

resultado("caso base n=0", 0, fibonacci(0))
resultado("caso base n=1", 1, fibonacci(1))
resultado("n=2", 1, fibonacci(2))
resultado("n=3", 2, fibonacci(3))
resultado("n=4", 3, fibonacci(4))
resultado("n=5", 5, fibonacci(5))
resultado("n=10", 55, fibonacci(10))
resultado("n=20", 6765, fibonacci(20))
resultado("n=30 limite leetcode", 832040, fibonacci(30))
resultado("n=50 profundidade media", 12586269025, fibonacci(50))
resultado("n=100 profundidade alta", 354224848179261915075, fibonacci(100))

escala("n=30", 30, lambda: fibonacci(30))
escala("n=300", 300, lambda: fibonacci(300))

finalizar()
