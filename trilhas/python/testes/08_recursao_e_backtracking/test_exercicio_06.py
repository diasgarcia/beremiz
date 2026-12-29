"""Testes do Exercício 06 — Permutations (LeetCode 46)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/08_recursao_e_backtracking/exercicio_06.py")
gerar_permutacoes = sol.gerar_permutacoes

iniciar(
    arquivo_fonte="exercicios/08_recursao_e_backtracking/exercicio_06.py",
    limite_ccn=6,
    metodos=["gerar_permutacoes"],
    modo="fundamentos",
)


def normalizar(lista: list[list[int]]) -> list[list[int]]:
    return sorted(lista)


resultado("lista vazia", [[]], normalizar(gerar_permutacoes([])))
resultado("unico elemento", [[1]], normalizar(gerar_permutacoes([1])))
resultado("unico negativo", [[-9]], normalizar(gerar_permutacoes([-9])))
resultado("dois elementos", [[0, 1], [1, 0]], normalizar(gerar_permutacoes([0, 1])))
resultado(
    "tres elementos leetcode",
    [
        [1, 2, 3],
        [1, 3, 2],
        [2, 1, 3],
        [2, 3, 1],
        [3, 1, 2],
        [3, 2, 1],
    ],
    normalizar(gerar_permutacoes([1, 2, 3])),
)
resultado(
    "negativos e zero",
    [
        [-1, 0, 2],
        [-1, 2, 0],
        [0, -1, 2],
        [0, 2, -1],
        [2, -1, 0],
        [2, 0, -1],
    ],
    normalizar(gerar_permutacoes([2, -1, 0])),
)

entrada = [1, 2, 3, 4]
saida = gerar_permutacoes(entrada)
resultado("quantidade 4!=24", 24, len(saida))
resultado("todas permutacoes unicas", 24, len({tuple(p) for p in saida}))
resultado("entrada preservada", [1, 2, 3, 4], entrada)
resultado("listas independentes copia na folha", 24, len({id(p) for p in saida}))

escala("n=5", 5, lambda: gerar_permutacoes([1, 2, 3, 4, 5]))
escala("n=6", 6, lambda: gerar_permutacoes([1, 2, 3, 4, 5, 6]))

finalizar()
