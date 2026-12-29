"""Testes do Exercício 08 — Combination Sum (LeetCode 39)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/08_recursao_e_backtracking/exercicio_08.py")
combinacoes_com_soma = sol.combinacoes_com_soma

iniciar(
    arquivo_fonte="exercicios/08_recursao_e_backtracking/exercicio_08.py",
    limite_ccn=6,
    metodos=["combinacoes_com_soma"],
    modo="fundamentos",
)


def normalizar(lista: list[list[int]]) -> list[list[int]]:
    return sorted([sorted(item) for item in lista])


resultado("alvo zero", [[]], normalizar(combinacoes_com_soma([2, 3], 0)))
resultado("candidatos vazios alvo positivo", [], normalizar(combinacoes_com_soma([], 5)))
resultado("sem combinacao valida", [], normalizar(combinacoes_com_soma([2], 1)))
resultado("alvo exato em um elemento", [[7]], normalizar(combinacoes_com_soma([7], 7)))
resultado(
    "exemplo leetcode 1",
    [[2, 2, 3], [7]],
    normalizar(combinacoes_com_soma([2, 3, 6, 7], 7)),
)
resultado(
    "exemplo leetcode 2",
    [[2, 2, 2, 2], [2, 3, 3], [3, 5]],
    normalizar(combinacoes_com_soma([2, 3, 5], 8)),
)

entrada = [7, 3, 2, 6]
saida = combinacoes_com_soma(entrada, 7)
resultado("candidatos desordenados", [[2, 2, 3], [7]], normalizar(saida))
resultado("entrada preservada", [7, 3, 2, 6], entrada)
resultado(
    "pares somando alvo impar sem solucao",
    [],
    normalizar(combinacoes_com_soma([2, 4, 6, 8], 9)),
)
resultado(
    "multipla reutilizacao do menor",
    [[1, 1, 1, 1], [1, 1, 2], [1, 3], [2, 2]],
    normalizar(combinacoes_com_soma([3, 1, 2], 4)),
)
resultado("listas independentes copia na folha", 4, len({id(c) for c in combinacoes_com_soma([1, 2, 3], 4)}))

escala("alvo=14", 14, lambda: combinacoes_com_soma([2, 3, 5, 7], 14))
escala("alvo=24", 24, lambda: combinacoes_com_soma([2, 3, 5, 7], 24))

finalizar()
