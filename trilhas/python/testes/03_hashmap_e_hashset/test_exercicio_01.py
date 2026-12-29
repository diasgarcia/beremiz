"""Testes do Exercício 01 — O Catálogo de Selos."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_01.py")
contar_autorizados = sol.contar_autorizados

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_01.py",
    limite_ccn=6,
    metodos=["contar_autorizados"],
    modo="fundamentos",
)

resultado("ambas vazias", 0, contar_autorizados([], []))
resultado("solicitados vazio", 0, contar_autorizados([], [1, 2, 3]))
resultado("autorizados vazio", 0, contar_autorizados([1, 2, 3], []))
resultado("unico elemento autorizado", 1, contar_autorizados([42], [42]))
resultado("unico elemento nao autorizado", 0, contar_autorizados([42], [7]))
resultado("duplicados em solicitados contam", 2, contar_autorizados([10, 20, 10, 30], [10, 40]))
resultado("duplicados em autorizados nao multiplicam", 2, contar_autorizados([-5, 0, 5], [0, -5, -5]))
resultado("sem match", 0, contar_autorizados([7, 8, 9], [1, 2, 3]))
resultado("todos iguais autorizados", 5, contar_autorizados([3, 3, 3, 3, 3], [3]))
resultado("zeros multiplos", 3, contar_autorizados([0, 0, 0, 1], [0]))
resultado("valores negativos", 3, contar_autorizados([-10, -20, -30, -10], [-10, -30]))
resultado("valores grandes", 2, contar_autorizados([10**9, -(10**9), 5], [10**9, -(10**9)]))

sol_in = [1, 2, 3]
aut_in = [2, 4]
resultado("preserva entradas", 1, contar_autorizados(sol_in, aut_in))
resultado("solicitados intacto", [1, 2, 3], sol_in)
resultado("autorizados intacto", [2, 4], aut_in)

peq_sol = list(range(2_000))
peq_aut = list(range(0, 2_000, 2))
grd_sol = list(range(20_000))
grd_aut = list(range(0, 20_000, 2))
escala("n=2000", 2_000, lambda: contar_autorizados(peq_sol, peq_aut))
escala("n=20000", 20_000, lambda: contar_autorizados(grd_sol, grd_aut))

finalizar()
