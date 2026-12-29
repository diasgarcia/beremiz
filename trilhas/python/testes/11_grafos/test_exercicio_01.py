"""Testes do Exercício 01 — Construção de Lista de Adjacência."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/11_grafos/exercicio_01.py")
construir_adjacencia = sol.construir_adjacencia

iniciar(
    arquivo_fonte="exercicios/11_grafos/exercicio_01.py",
    limite_ccn=6,
    metodos=["construir_adjacencia"],
    modo="fundamentos",
)

resultado("grafo vazio", [], construir_adjacencia(0, []))
resultado("vertice isolado unico", [[]], construir_adjacencia(1, []))
resultado("sem arestas tres vertices", [[], [], []], construir_adjacencia(3, []))
resultado(
    "nao direcionado cadeia",
    [[1], [0, 2], [1]],
    construir_adjacencia(3, [(0, 1), (1, 2)]),
)
resultado(
    "direcionado cadeia",
    [[1], [2], []],
    construir_adjacencia(3, [(0, 1), (1, 2)], direcionado=True),
)
resultado(
    "nao direcionado triangulo ciclo simples",
    [[1, 2], [0, 2], [1, 0]],
    construir_adjacencia(3, [(0, 1), (1, 2), (2, 0)]),
)
resultado(
    "direcionado ciclo simples",
    [[1], [2], [0]],
    construir_adjacencia(3, [(0, 1), (1, 2), (2, 0)], direcionado=True),
)
resultado(
    "auto laco nao direcionado sem duplicar",
    [[0], []],
    construir_adjacencia(2, [(0, 0)]),
)
resultado(
    "auto laco direcionado",
    [[0], []],
    construir_adjacencia(2, [(0, 0)], direcionado=True),
)
resultado(
    "componentes desconexos e vertice isolado",
    [[1], [0], [], [4], [3]],
    construir_adjacencia(5, [(0, 1), (3, 4)]),
)

arestas_peq = [(i, (i + 1) % 1_000) for i in range(1_000)]
arestas_grd = [(i, (i + 1) % 10_000) for i in range(10_000)]
escala("n=1000", 1_000, lambda: construir_adjacencia(1_000, arestas_peq))
escala("n=10000", 10_000, lambda: construir_adjacencia(10_000, arestas_grd))

finalizar()
