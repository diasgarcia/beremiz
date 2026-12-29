"""Testes do Exercício 08 — Two Sum (LeetCode 1)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_08.py")
two_sum = sol.two_sum

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_08.py",
    limite_ccn=5,
    metodos=["two_sum"],
    modo="fundamentos",
)

resultado("exemplo 1 do LeetCode", [0, 1], two_sum([2, 7, 11, 15], 9))
resultado("exemplo 2 do LeetCode protecao mesmo indice", [1, 2], two_sum([3, 2, 4], 6))
resultado("exemplo 3 do LeetCode duplicados", [0, 1], two_sum([3, 3], 6))
resultado("lista vazia", [], two_sum([], 0))
resultado("unico elemento", [], two_sum([5], 10))
resultado("sem solucao", [], two_sum([1, 2, 3, 4], 10))
resultado("valores negativos alvo zero", [0, 2], two_sum([-3, 4, 3, 90], 0))
resultado("apenas negativos", [1, 3], two_sum([-10, -4, -1, -6], -10))
resultado("zeros multiplos alvo zero", [0, 2], two_sum([0, 4, 0], 0))
resultado("par no fim da lista", [3, 4], two_sum([10, 20, 30, 4, 5], 9))
resultado("todos iguais alvo valido", [0, 1], two_sum([7, 7, 7, 7], 14))
resultado("todos iguais sem solucao", [], two_sum([7, 7, 7], 10))
resultado("valores grandes", [0, 2], two_sum([10**9, 5, -(10**9)], 0))

entrada = [3, 2, 4]
resultado("preserva entrada", [1, 2], two_sum(entrada, 6))
resultado("entrada intacta", [3, 2, 4], entrada)

pequeno = list(range(2_000))
grande = list(range(20_000))
escala("n=2000", 2_000, lambda: two_sum(pequeno, -1))
escala("n=20000", 20_000, lambda: two_sum(grande, -1))

finalizar()
