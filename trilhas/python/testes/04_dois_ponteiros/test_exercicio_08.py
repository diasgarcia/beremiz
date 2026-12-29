"""Testes do Exercício 08 — Barcos de Resgate nas Extremidades."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/04_dois_ponteiros/exercicio_08.py")
minimo_barcos_resgate = sol.minimo_barcos_resgate

iniciar(
    arquivo_fonte="exercicios/04_dois_ponteiros/exercicio_08.py",
    limite_ccn=5,
    metodos=["minimo_barcos_resgate"],
    modo="fundamentos",
)

resultado("array vazio", 0, minimo_barcos_resgate([], 5))
resultado("uma pessoa", 1, minimo_barcos_resgate([3], 5))
resultado("duas pessoas cabem juntas", 1, minimo_barcos_resgate([1, 2], 3))
resultado("duas pessoas nao cabem juntas", 2, minimo_barcos_resgate([2, 3], 4))
resultado("todos iguais cabem em pares", 2, minimo_barcos_resgate([2, 2, 2, 2], 4))
resultado("todos iguais impar", 3, minimo_barcos_resgate([2, 2, 2, 2, 2], 4))
resultado("todos no limite maximo", 4, minimo_barcos_resgate([5, 5, 5, 5], 5))
resultado("mistura classica", 3, minimo_barcos_resgate([1, 2, 2, 3], 3))
resultado("pesados sozinhos e leves juntos", 4, minimo_barcos_resgate([3, 3, 4, 5], 5))
resultado("duplicados nas extremidades", 3, minimo_barcos_resgate([1, 1, 2, 3, 5, 5], 6))
resultado("valores grandes", 2, minimo_barcos_resgate([400_000_000, 600_000_000, 1_000_000_000], 1_000_000_000))

original = [1, 2, 2, 3]
resultado("entrada preservada retorno", 3, minimo_barcos_resgate(original, 3))
resultado("entrada inalterada", [1, 2, 2, 3], original)

dados_pequenos = [1 + (i % 100) for i in range(2_000)]
dados_pequenos.sort()
dados_grandes = [1 + (i % 100) for i in range(20_000)]
dados_grandes.sort()
escala("n=2000", 2_000, lambda: minimo_barcos_resgate(dados_pequenos, 100))
escala("n=20000", 20_000, lambda: minimo_barcos_resgate(dados_grandes, 100))

finalizar()
