"""Testes do Exercício 12 — Subarray Sum Equals K (LeetCode 560)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_12.py")
subarray_sum = sol.subarray_sum

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_12.py",
    limite_ccn=4,
    metodos=["subarray_sum"],
    modo="fundamentos",
)

resultado("exemplo 1 do LeetCode", 2, subarray_sum([1, 1, 1], 2))
resultado("exemplo 2 do LeetCode", 2, subarray_sum([1, 2, 3], 3))
resultado("lista vazia", 0, subarray_sum([], 0))
resultado("unico elemento igual a k", 1, subarray_sum([5], 5))
resultado("unico elemento diferente de k", 0, subarray_sum([5], 3))
resultado("unico zero k zero", 1, subarray_sum([0], 0))
resultado("zeros multiplos k zero", 6, subarray_sum([0, 0, 0], 0))
resultado("negativos e zero k zero", 3, subarray_sum([1, -1, 0], 0))
resultado("negativos com k zero", 1, subarray_sum([-1, -1, 1], 0))
resultado("k negativo", 3, subarray_sum([-2, -1, -3, 1], -3))
resultado("sem solucao", 0, subarray_sum([2, 4, 6], 5))
resultado("subarrays sobrepostos", 4, subarray_sum([3, 4, 7, 2, -3, 1, 4, 2], 7))
resultado("todos iguais soma completa", 1, subarray_sum([2, 2, 2], 6))
resultado("alternancia de sinais", 4, subarray_sum([1, -1, 1, -1], 0))

entrada = [1, 2, 3]
resultado("preserva entrada", 2, subarray_sum(entrada, 3))
resultado("entrada intacta", [1, 2, 3], entrada)

pequeno = [1, -1, 2, -2] * 500
grande = [1, -1, 2, -2] * 5_000
escala("n=2000", 2_000, lambda: subarray_sum(pequeno, 0))
escala("n=20000", 20_000, lambda: subarray_sum(grande, 0))

finalizar()
