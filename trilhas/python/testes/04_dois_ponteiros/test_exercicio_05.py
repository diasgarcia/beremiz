"""Testes do Exercício 05 — Two Sum II - Input Array Is Sorted (LeetCode 167)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/04_dois_ponteiros/exercicio_05.py")
two_sum = sol.two_sum

iniciar(
    arquivo_fonte="exercicios/04_dois_ponteiros/exercicio_05.py",
    limite_ccn=6,
    metodos=["two_sum"],
    modo="fundamentos",
)

resultado("array vazio", [], two_sum([], 0))
resultado("um elemento", [], two_sum([5], 10))
resultado("exemplo 1 do LeetCode", [1, 2], two_sum([2, 7, 11, 15], 9))
resultado("exemplo 2 do LeetCode", [1, 3], two_sum([2, 3, 4], 6))
resultado("exemplo 3 do LeetCode negativos", [1, 2], two_sum([-1, 0], -1))
resultado("todos negativos", [2, 4], two_sum([-20, -10, -5, -3], -13))
resultado("todos positivos sem solucao", [], two_sum([1, 2, 4, 8], 100))
resultado("todos iguais com solucao", [1, 4], two_sum([5, 5, 5, 5], 10))
resultado("duplicados no inicio e fim", [3, 4], two_sum([1, 1, 4, 6, 20, 20], 10))
resultado("par no final da lista", [4, 5], two_sum([1, 2, 3, 10, 20], 30))
resultado("zero mais zero", [2, 3], two_sum([-5, 0, 0, 7], 0))

original = [2, 7, 11, 15]
resultado("entrada preservada retorno", [1, 2], two_sum(original, 9))
resultado("entrada inalterada", [2, 7, 11, 15], original)

dados_pequenos = list(range(1, 2_001))
dados_grandes = list(range(1, 20_001))
escala("n=2000", 2_000, lambda: two_sum(dados_pequenos, 3_999))
escala("n=20000", 20_000, lambda: two_sum(dados_grandes, 39_999))

finalizar()
