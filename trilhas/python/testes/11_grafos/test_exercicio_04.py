"""Testes do Exercício 04 — Menor Caminho em Grafo Não Ponderado (BFS)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/11_grafos/exercicio_04.py")
menor_distancia = sol.menor_distancia

iniciar(
    arquivo_fonte="exercicios/11_grafos/exercicio_04.py",
    limite_ccn=8,
    metodos=["menor_distancia", "_montar_grafo"],
    modo="fundamentos",
)

resultado("grafo vazio", -1, menor_distancia(0, [], 0, 0))
resultado("origem igual destino vertice isolado", 0, menor_distancia(1, [], 0, 0))
resultado("destino inalcancavel sem arestas", -1, menor_distancia(3, [], 0, 2))
resultado("aresta direta", 1, menor_distancia(2, [(0, 1)], 0, 1))
resultado(
    "atalho mais curto que cadeia",
    1,
    menor_distancia(4, [(0, 1), (1, 2), (2, 3), (0, 3)], 0, 3),
)
resultado(
    "dois caminhos tamanhos diferentes",
    2,
    menor_distancia(5, [(0, 1), (1, 2), (2, 4), (0, 3), (3, 4)], 0, 4),
)
resultado(
    "componentes desconexos inalcancavel",
    -1,
    menor_distancia(5, [(0, 1), (1, 2), (3, 4)], 0, 4),
)
resultado(
    "ciclo simples distancia metade",
    3,
    menor_distancia(6, [(0, 1), (1, 2), (2, 3), (3, 4), (4, 5), (5, 0)], 0, 3),
)
resultado(
    "auto laco nao atrapalha distancia",
    2,
    menor_distancia(4, [(0, 0), (0, 1), (1, 1), (1, 2)], 0, 2),
)
resultado(
    "grafo em diamante evita duplicata na fila",
    2,
    menor_distancia(4, [(0, 1), (0, 2), (1, 3), (2, 3)], 0, 3),
)

arestas_peq = [(i, i + 1) for i in range(999)] + [(i, i + 2) for i in range(998)]
arestas_grd = [(i, i + 1) for i in range(9_999)] + [(i, i + 2) for i in range(9_998)]
escala("n=1000", 1_000, lambda: menor_distancia(1_000, arestas_peq, 0, 999))
escala("n=10000", 10_000, lambda: menor_distancia(10_000, arestas_grd, 0, 9_999))

finalizar()
