"""Testes do Exercício 07 — O Par de Pesos Exatos."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_07.py")
existe_par_com_soma = sol.existe_par_com_soma

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_07.py",
    limite_ccn=5,
    metodos=["existe_par_com_soma"],
    modo="fundamentos",
)

resultado("lista vazia", False, existe_par_com_soma([], 0))
resultado("unico elemento metade do alvo", False, existe_par_com_soma([3], 6))
resultado("unico elemento zero alvo zero", False, existe_par_com_soma([0], 0))
resultado("metade do alvo sem par", False, existe_par_com_soma([3, 1, 4], 6))
resultado("dois elementos iguais metade do alvo", True, existe_par_com_soma([3, 3], 6))
resultado("dois zeros alvo zero", True, existe_par_com_soma([0, 0], 0))
resultado("zeros multiplos alvo nao zero", False, existe_par_com_soma([0, 0, 0], 5))
resultado("par no inicio", True, existe_par_com_soma([2, 7, 11, 15], 9))
resultado("par no fim", True, existe_par_com_soma([1, 2, 3, 8, 9], 17))
resultado("sem solucao", False, existe_par_com_soma([1, 2, 3, 4], 10))
resultado("valores negativos soma negativa", True, existe_par_com_soma([-5, -2, 8, -3], -7))
resultado("positivo e negativo somando zero", True, existe_par_com_soma([-4, 1, 4], 0))
resultado("todos iguais sem solucao", False, existe_par_com_soma([5, 5, 5], 12))
resultado("valores grandes", True, existe_par_com_soma([10**9, -(10**9), 7], 0))

entrada = [3, 2, 4]
resultado("exemplo 3 2 4 alvo 6", True, existe_par_com_soma(entrada, 6))
resultado("entrada preservada", [3, 2, 4], entrada)

pequeno = list(range(2_000))
grande = list(range(20_000))
escala("n=2000", 2_000, lambda: existe_par_com_soma(pequeno, -1))
escala("n=20000", 20_000, lambda: existe_par_com_soma(grande, -1))

finalizar()
