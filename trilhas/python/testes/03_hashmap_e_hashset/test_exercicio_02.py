"""Testes do Exercício 02 — As Mercadorias em Comum."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_02.py")
intersecao_e_exclusivos = sol.intersecao_e_exclusivos

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_02.py",
    limite_ccn=6,
    metodos=["intersecao_e_exclusivos"],
    modo="fundamentos",
)

resultado("ambas vazias", ([], []), intersecao_e_exclusivos([], []))
resultado("primeira vazia", ([], []), intersecao_e_exclusivos([], [1, 2, 3]))
resultado("segunda vazia", ([], [1, 2]), intersecao_e_exclusivos([1, 2, 1], []))
resultado("unico igual", ([7], []), intersecao_e_exclusivos([7], [7]))
resultado("unico diferente", ([], [7]), intersecao_e_exclusivos([7], [8]))
resultado("misto com duplicados", ([2], [4, 1]), intersecao_e_exclusivos([4, 2, 4, 1, 2], [2, 5]))
resultado("todos iguais na intersecao", ([3], []), intersecao_e_exclusivos([3, 3, 3], [3, 3]))
resultado("sem intersecao", ([], [5, 1, 9]), intersecao_e_exclusivos([5, 1, 9, 5], [2, 4, 6]))
resultado("zeros e negativos", ([-1], [0, -5]), intersecao_e_exclusivos([0, -1, 0, -5, -1], [-1, 10]))
resultado("tamanhos bem diferentes", ([99, 1], [42]), intersecao_e_exclusivos([99, 42, 1], [1, 2, 3, 99, 100]))
resultado("ordem preservada sem ordenar", ([30, 10], [20]), intersecao_e_exclusivos([30, 20, 10, 30], [10, 30]))

a_in = [3, 1, 2]
b_in = [2, 4]
resultado("preserva listas", ([2], [3, 1]), intersecao_e_exclusivos(a_in, b_in))
resultado("primeira intacta", [3, 1, 2], a_in)
resultado("segunda intacta", [2, 4], b_in)

peq_a = [i % 1_000 for i in range(2_000)]
peq_b = list(range(500, 1_500))
grd_a = [i % 10_000 for i in range(20_000)]
grd_b = list(range(5_000, 15_000))
escala("n=2000", 2_000, lambda: intersecao_e_exclusivos(peq_a, peq_b))
escala("n=20000", 20_000, lambda: intersecao_e_exclusivos(grd_a, grd_b))

finalizar()
