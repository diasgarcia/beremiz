"""Testes do Exercício 09 — Container With Most Water (LeetCode 11)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/04_dois_ponteiros/exercicio_09.py")
max_area = sol.max_area

iniciar(
    arquivo_fonte="exercicios/04_dois_ponteiros/exercicio_09.py",
    limite_ccn=6,
    metodos=["max_area"],
    modo="fundamentos",
)

resultado("array vazio", 0, max_area([]))
resultado("uma parede", 0, max_area([5]))
resultado("duas paredes iguais", 1, max_area([1, 1]))
resultado("exemplo 1 do LeetCode", 49, max_area([1, 8, 6, 2, 5, 4, 8, 3, 7]))
resultado("alturas com zero nas pontas", 0, max_area([0, 10, 0]))
resultado("todas alturas zero", 0, max_area([0, 0, 0, 0]))
resultado("alturas com zero no meio", 15, max_area([5, 0, 0, 5]))
resultado("todas alturas iguais", 20, max_area([5, 5, 5, 5, 5]))
resultado("melhor area nas pontas", 16, max_area([4, 3, 2, 1, 4]))
resultado("melhor area estreita e muito alta no meio", 100, max_area([1, 2, 100, 100, 2, 1]))
resultado("alturas estritamente crescentes", 6, max_area([1, 2, 3, 4, 5]))
resultado("alturas estritamente decrescentes", 6, max_area([5, 4, 3, 2, 1]))

original = [1, 8, 6, 2, 5, 4, 8, 3, 7]
resultado("entrada preservada retorno", 49, max_area(original))
resultado("entrada inalterada", [1, 8, 6, 2, 5, 4, 8, 3, 7], original)

dados_pequenos = [(i * 37) % 500 for i in range(2_000)]
dados_grandes = [(i * 37) % 500 for i in range(20_000)]
escala("n=2000", 2_000, lambda: max_area(dados_pequenos))
escala("n=20000", 20_000, lambda: max_area(dados_grandes))

finalizar()
