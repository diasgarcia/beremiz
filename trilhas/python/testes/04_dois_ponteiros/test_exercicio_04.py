"""Testes do Exercício 04 — A Balança Ordenada."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/04_dois_ponteiros/exercicio_04.py")
existe_par_com_soma = sol.existe_par_com_soma

iniciar(
    arquivo_fonte="exercicios/04_dois_ponteiros/exercicio_04.py",
    limite_ccn=6,
    metodos=["existe_par_com_soma"],
    modo="fundamentos",
)

resultado("array vazio", False, existe_par_com_soma([], 0))
resultado("um elemento igual a metade", False, existe_par_com_soma([5], 10))
resultado("dois elementos somam alvo", True, existe_par_com_soma([2, 7], 9))
resultado("dois elementos sem solucao", False, existe_par_com_soma([2, 7], 10))
resultado("todos iguais com solucao", True, existe_par_com_soma([3, 3, 3, 3], 6))
resultado("todos iguais sem solucao", False, existe_par_com_soma([3, 3, 3], 7))
resultado("todos negativos com solucao", True, existe_par_com_soma([-10, -7, -4, -1], -11))
resultado("todos negativos sem solucao", False, existe_par_com_soma([-10, -7, -4, -1], 5))
resultado("par nas extremidades", True, existe_par_com_soma([-5, 1, 4, 9, 20], 15))
resultado("par no meio com duplicados nas pontas", True, existe_par_com_soma([1, 1, 3, 6, 10, 10], 9))
resultado("alvo exige dois indices distintos", False, existe_par_com_soma([1, 4, 8], 8))
resultado("valores grandes", True, existe_par_com_soma([-(10**9), 0, 10**9], 0))

original = [-5, -2, 0, 3, 8]
resultado("entrada preservada retorno", True, existe_par_com_soma(original, 1))
resultado("entrada inalterada", [-5, -2, 0, 3, 8], original)

dados_pequenos = list(range(2_000))
dados_grandes = list(range(20_000))
escala("n=2000", 2_000, lambda: existe_par_com_soma(dados_pequenos, 3_999))
escala("n=20000", 20_000, lambda: existe_par_com_soma(dados_grandes, 39_999))

finalizar()
