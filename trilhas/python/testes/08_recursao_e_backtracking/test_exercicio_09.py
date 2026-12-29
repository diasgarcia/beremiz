"""Testes do Exercício 09 — Subconjuntos Únicos com Elementos Duplicados."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/08_recursao_e_backtracking/exercicio_09.py")
subconjuntos_unicos = sol.subconjuntos_unicos

iniciar(
    arquivo_fonte="exercicios/08_recursao_e_backtracking/exercicio_09.py",
    limite_ccn=6,
    metodos=["subconjuntos_unicos"],
    modo="fundamentos",
)


def normalizar(lista: list[list[int]]) -> list[list[int]]:
    return sorted([sorted(item) for item in lista])


resultado("lista vazia", [[]], normalizar(subconjuntos_unicos([])))
resultado("unico elemento", [[], [5]], normalizar(subconjuntos_unicos([5])))
resultado("todos iguais", [[], [2], [2, 2], [2, 2, 2]], normalizar(subconjuntos_unicos([2, 2, 2])))
resultado(
    "duplicata no final",
    [[], [1], [1, 2], [1, 2, 2], [2], [2, 2]],
    normalizar(subconjuntos_unicos([1, 2, 2])),
)

entrada = [2, 1, 2]
saida = subconjuntos_unicos(entrada)
resultado(
    "duplicatas fora de ordem",
    [[], [1], [1, 2], [1, 2, 2], [2], [2, 2]],
    normalizar(saida),
)
resultado("entrada preservada", [2, 1, 2], entrada)
resultado(
    "dois pares repetidos",
    [[], [1], [1, 1], [1, 1, 2], [1, 1, 2, 2], [1, 2], [1, 2, 2], [2], [2, 2]],
    normalizar(subconjuntos_unicos([2, 1, 2, 1])),
)
resultado(
    "negativos duplicados",
    [[], [-1], [-1, -1], [-1, -1, 0], [-1, 0], [0]],
    normalizar(subconjuntos_unicos([0, -1, -1])),
)
resultado(
    "todos distintos mantem 2^n",
    8,
    len(subconjuntos_unicos([3, 1, 2])),
)
resultado("listas independentes copia na folha", 6, len({id(s) for s in saida}))

escala("n=8", 8, lambda: subconjuntos_unicos([1, 2, 2, 3, 4, 4, 5, 6]))
escala("n=11", 11, lambda: subconjuntos_unicos([1, 2, 2, 3, 4, 4, 5, 6, 7, 8, 9]))

finalizar()
