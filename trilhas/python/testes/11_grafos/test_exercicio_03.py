"""Testes do Exercício 03 — Contagem de Componentes Conexos."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/11_grafos/exercicio_03.py")
contar_componentes = sol.contar_componentes

iniciar(
    arquivo_fonte="exercicios/11_grafos/exercicio_03.py",
    limite_ccn=8,
    metodos=["contar_componentes", "_explorar_componente"],
    modo="fundamentos",
)

resultado("grafo vazio", 0, contar_componentes(0, []))
resultado("um vertice isolado", 1, contar_componentes(1, []))
resultado("quatro vertices isolados", 4, contar_componentes(4, []))
resultado("dois componentes", 2, contar_componentes(5, [(0, 1), (1, 2), (3, 4)]))
resultado(
    "componente unico em cadeia",
    1,
    contar_componentes(5, [(0, 1), (1, 2), (2, 3), (3, 4)]),
)
resultado(
    "ciclo simples mais isolados",
    3,
    contar_componentes(5, [(0, 1), (1, 2), (2, 0)]),
)
resultado(
    "auto lacos nao conectam vertices diferentes",
    3,
    contar_componentes(3, [(0, 0), (1, 1), (2, 2)]),
)
resultado(
    "arestas repetidas e paralelas",
    2,
    contar_componentes(4, [(0, 1), (1, 0), (0, 1), (2, 3)]),
)
resultado(
    "tres ciclos desconexos",
    3,
    contar_componentes(
        6,
        [(0, 1), (1, 0), (2, 3), (3, 2), (4, 5), (5, 4)],
    ),
)
resultado(
    "estrela conectando todos",
    1,
    contar_componentes(6, [(0, 1), (0, 2), (0, 3), (0, 4), (0, 5)]),
)

arestas_peq = [(i, i + 1) for i in range(0, 999, 2)]
arestas_grd = [(i, i + 1) for i in range(0, 9_999, 2)]
escala("n=1000", 1_000, lambda: contar_componentes(1_000, arestas_peq))
escala("n=10000", 10_000, lambda: contar_componentes(10_000, arestas_grd))

finalizar()
