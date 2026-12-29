"""Testes do Exercício 05 — Subsets (LeetCode 78)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/08_recursao_e_backtracking/exercicio_05.py")
gerar_subconjuntos = sol.gerar_subconjuntos

iniciar(
    arquivo_fonte="exercicios/08_recursao_e_backtracking/exercicio_05.py",
    limite_ccn=5,
    metodos=["gerar_subconjuntos"],
    modo="fundamentos",
)


def normalizar(lista: list[list[int]]) -> list[list[int]]:
    return sorted([sorted(item) for item in lista])


resultado("lista vazia", [[]], normalizar(gerar_subconjuntos([])))
resultado("unico elemento zero", [[], [0]], normalizar(gerar_subconjuntos([0])))
resultado("unico elemento negativo", [[], [-5]], normalizar(gerar_subconjuntos([-5])))
resultado(
    "dois elementos",
    [[], [1], [1, 2], [2]],
    normalizar(gerar_subconjuntos([1, 2])),
)
resultado(
    "tres elementos leetcode",
    [[], [1], [1, 2], [1, 2, 3], [1, 3], [2], [2, 3], [3]],
    normalizar(gerar_subconjuntos([1, 2, 3])),
)
resultado(
    "negativos e positivos",
    [[], [-2], [-2, 0], [-2, 0, 4], [-2, 4], [0], [0, 4], [4]],
    normalizar(gerar_subconjuntos([-2, 0, 4])),
)

entrada = [10, 20, 30, 40]
saida = gerar_subconjuntos(entrada)
resultado("quantidade 2^4=16", 16, len(saida))
resultado("sem subconjuntos duplicados", 16, len({tuple(sorted(s)) for s in saida}))
resultado("entrada preservada", [10, 20, 30, 40], entrada)

ids_unicos = len({id(sub) for sub in saida})
resultado("listas independentes copia na folha", 16, ids_unicos)

escala("n=8", 8, lambda: gerar_subconjuntos(list(range(8))))
escala("n=11", 11, lambda: gerar_subconjuntos(list(range(11))))

finalizar()
