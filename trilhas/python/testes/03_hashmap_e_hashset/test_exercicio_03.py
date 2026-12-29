"""Testes do Exercício 03 — Contains Duplicate (LeetCode 217)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_03.py")
contains_duplicate = sol.contains_duplicate

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_03.py",
    limite_ccn=5,
    metodos=["contains_duplicate"],
    modo="fundamentos",
)

resultado("exemplo 1 do LeetCode", True, contains_duplicate([1, 2, 3, 1]))
resultado("exemplo 2 do LeetCode", False, contains_duplicate([1, 2, 3, 4]))
resultado("exemplo 3 do LeetCode", True, contains_duplicate([1, 1, 1, 3, 3, 4, 3, 2, 4, 2]))
resultado("lista vazia", False, contains_duplicate([]))
resultado("unico elemento", False, contains_duplicate([42]))
resultado("dois iguais", True, contains_duplicate([5, 5]))
resultado("dois distintos", False, contains_duplicate([5, 6]))
resultado("todos iguais", True, contains_duplicate([7, 7, 7, 7]))
resultado("zeros multiplos", True, contains_duplicate([1, 0, 2, 0]))
resultado("zero unico", False, contains_duplicate([0, 1, -1]))
resultado("valores negativos duplicados", True, contains_duplicate([-10, -20, -30, -10]))
resultado("valores negativos distintos", False, contains_duplicate([-1, -2, -3, -4]))
resultado("duplicado apenas no fim", True, contains_duplicate([1, 2, 3, 4, 5, 5]))
resultado("valores extremos", True, contains_duplicate([10**9, -(10**9), 10**9]))

entrada = [10, 20, 30, 40]
resultado("preserva entrada", False, contains_duplicate(entrada))
resultado("entrada intacta", [10, 20, 30, 40], entrada)

pequeno = list(range(2_000))
grande = list(range(20_000))
escala("n=2000", 2_000, lambda: contains_duplicate(pequeno))
escala("n=20000", 20_000, lambda: contains_duplicate(grande))

finalizar()
