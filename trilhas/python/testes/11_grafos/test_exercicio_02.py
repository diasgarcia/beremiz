"""Testes do Exercício 02 — Existência de Caminho com DFS e Visitados."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/11_grafos/exercicio_02.py")
existe_caminho = sol.existe_caminho

iniciar(
    arquivo_fonte="exercicios/11_grafos/exercicio_02.py",
    limite_ccn=8,
    metodos=["existe_caminho", "_montar_grafo"],
    modo="fundamentos",
)

resultado("grafo vazio", False, existe_caminho(0, [], 0, 0))
resultado("vertice isolado para si mesmo", True, existe_caminho(1, [], 0, 0))
resultado("vertices isolados sem arestas", False, existe_caminho(3, [], 0, 2))
resultado("conexao direta", True, existe_caminho(2, [(0, 1)], 0, 1))
resultado("caminho em ciclo simples", True, existe_caminho(3, [(0, 1), (1, 2), (2, 0)], 0, 2))
resultado(
    "componentes desconexos com ciclos",
    False,
    existe_caminho(6, [(0, 1), (0, 2), (1, 2), (3, 5), (5, 4), (4, 3)], 0, 5),
)
resultado(
    "auto laco nao causa loop infinito",
    False,
    existe_caminho(3, [(0, 0), (0, 1), (1, 1)], 0, 2),
)
resultado(
    "auto laco com caminho valido",
    True,
    existe_caminho(3, [(0, 0), (0, 1), (1, 2)], 0, 2),
)
resultado(
    "caminho indireto longo",
    True,
    existe_caminho(6, [(0, 1), (1, 2), (2, 3), (3, 4), (4, 5)], 0, 5),
)
resultado(
    "destino e vertice isolado",
    False,
    existe_caminho(5, [(0, 1), (1, 2), (2, 3), (3, 0)], 0, 4),
)

arestas_peq = [(i, i + 1) for i in range(999)]
arestas_grd = [(i, i + 1) for i in range(9_999)]
escala("n=1000", 1_000, lambda: existe_caminho(1_000, arestas_peq, 0, 999))
escala("n=10000", 10_000, lambda: existe_caminho(10_000, arestas_grd, 0, 9_999))

finalizar()
