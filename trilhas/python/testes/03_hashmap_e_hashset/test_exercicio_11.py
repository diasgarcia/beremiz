"""Testes do Exercício 11 — Trechos de Saldo Zero."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_11.py")
existe_subarray_soma_zero = sol.existe_subarray_soma_zero

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_11.py",
    limite_ccn=5,
    metodos=["existe_subarray_soma_zero"],
    modo="fundamentos",
)

resultado("lista vazia", False, existe_subarray_soma_zero([]))
resultado("unico elemento zero", True, existe_subarray_soma_zero([0]))
resultado("unico elemento positivo", False, existe_subarray_soma_zero([5]))
resultado("unico elemento negativo", False, existe_subarray_soma_zero([-5]))
resultado("dois elementos opostos", True, existe_subarray_soma_zero([3, -3]))
resultado("subarray no meio", True, existe_subarray_soma_zero([4, 2, -3, 1, 6]))
resultado("subarray comecando no indice zero", True, existe_subarray_soma_zero([2, 3, -5, 7]))
resultado("subarray terminando no fim", True, existe_subarray_soma_zero([10, 4, -1, -3]))
resultado("zero isolado no meio", True, existe_subarray_soma_zero([5, 0, 9]))
resultado("todos zeros", True, existe_subarray_soma_zero([0, 0, 0]))
resultado("apenas positivos sem solucao", False, existe_subarray_soma_zero([1, 2, 3, 4]))
resultado("apenas negativos sem solucao", False, existe_subarray_soma_zero([-1, -2, -3, -4]))
resultado("mistura sem soma zero", False, existe_subarray_soma_zero([10, -3, 5, -1]))
resultado("valores grandes cancelando", True, existe_subarray_soma_zero([10**9, 5, -5, -(10**9)]))

entrada = [1, 2, -3, 4]
resultado("preserva entrada", True, existe_subarray_soma_zero(entrada))
resultado("entrada intacta", [1, 2, -3, 4], entrada)

pequeno = [1] * 2_000
grande = [1] * 20_000
escala("n=2000", 2_000, lambda: existe_subarray_soma_zero(pequeno))
escala("n=20000", 20_000, lambda: existe_subarray_soma_zero(grande))

finalizar()
