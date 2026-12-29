"""Testes do Exercício 07 — Pares Únicos na Estrada Ordenada."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/04_dois_ponteiros/exercicio_07.py")
pares_unicos_soma = sol.pares_unicos_soma

iniciar(
    arquivo_fonte="exercicios/04_dois_ponteiros/exercicio_07.py",
    limite_ccn=8,
    metodos=["pares_unicos_soma"],
    modo="fundamentos",
)

resultado("array vazio", [], pares_unicos_soma([], 0))
resultado("um elemento", [], pares_unicos_soma([4], 8))
resultado("dois elementos validos", [[2, 5]], pares_unicos_soma([2, 5], 7))
resultado("dois elementos invalidos", [], pares_unicos_soma([2, 5], 9))
resultado("todos iguais produz par unico", [[2, 2]], pares_unicos_soma([2, 2, 2, 2, 2], 4))
resultado("duplicados no inicio e fim", [[1, 4], [2, 3]], pares_unicos_soma([1, 1, 1, 2, 3, 4, 4, 4], 5))
resultado("multiplos pares simetricos", [[-3, 3], [-2, 2], [-1, 1]], pares_unicos_soma([-3, -2, -1, 0, 1, 2, 3], 0))
resultado("todos negativos", [[-7, -1], [-5, -3]], pares_unicos_soma([-7, -7, -5, -3, -1, -1], -8))
resultado("sem solucao", [], pares_unicos_soma([1, 2, 3, 4], 20))
resultado("duplicados no meio", [[3, 3]], pares_unicos_soma([1, 3, 3, 3, 9], 6))
resultado("unico zero nao forma par com zero", [], pares_unicos_soma([-2, 0, 5], 0))

original = [1, 1, 2, 3, 4, 4]
resultado("entrada preservada retorno", [[1, 4], [2, 3]], pares_unicos_soma(original, 5))
resultado("entrada inalterada", [1, 1, 2, 3, 4, 4], original)

dados_pequenos = [i // 2 for i in range(2_000)]
dados_grandes = [i // 2 for i in range(20_000)]
escala("n=2000", 2_000, lambda: pares_unicos_soma(dados_pequenos, 999))
escala("n=20000", 20_000, lambda: pares_unicos_soma(dados_grandes, 9_999))

finalizar()
