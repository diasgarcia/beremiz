"""Testes do Exercício 07 — O Menor Elo da Roda Girada."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/07_busca_binaria/exercicio_07.py")
encontrar_minimo_rotacionado = sol.encontrar_minimo_rotacionado

iniciar(
    arquivo_fonte="exercicios/07_busca_binaria/exercicio_07.py",
    limite_ccn=6,
    metodos=["encontrar_minimo_rotacionado"],
    modo="fundamentos",
)

resultado("array vazio", None, encontrar_minimo_rotacionado([]))
resultado("unico elemento", 5, encontrar_minimo_rotacionado([5]))
resultado("dois elementos rotacionados", 1, encontrar_minimo_rotacionado([2, 1]))
resultado("dois elementos nao rotacionados", 1, encontrar_minimo_rotacionado([1, 2]))
resultado("exemplo 1 rotacao no meio", 1, encontrar_minimo_rotacionado([3, 4, 5, 1, 2]))
resultado("exemplo 2 rotacao classica", 0, encontrar_minimo_rotacionado([4, 5, 6, 7, 0, 1, 2]))
resultado("sem rotacao efetiva", 11, encontrar_minimo_rotacionado([11, 13, 15, 17]))
resultado("minimo na ultima posicao", -10, encontrar_minimo_rotacionado([1, 2, 3, 4, 5, -10]))
resultado("minimo na segunda posicao", -3, encontrar_minimo_rotacionado([100, -3, -2, 0, 5]))
resultado("valores grandes negativos", -(10**9), encontrar_minimo_rotacionado([0, 10**9, -(10**9), -1]))

original = [4, 5, 6, 7, 0, 1, 2]
resultado("entrada preservada", 0, encontrar_minimo_rotacionado(original))
resultado("lista original intacta", [4, 5, 6, 7, 0, 1, 2], original)

arr_pequeno = list(range(700, 2_000)) + list(range(0, 700))
arr_grande = list(range(7_000, 20_000)) + list(range(0, 7_000))
escala("n=2000", 2_000, lambda: encontrar_minimo_rotacionado(arr_pequeno))
escala("n=20000", 20_000, lambda: encontrar_minimo_rotacionado(arr_grande))

finalizar()
