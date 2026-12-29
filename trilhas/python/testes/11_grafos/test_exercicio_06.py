"""Testes do Exercício 06 — Boss LeetCode #133: Clonar Grafo com Ciclos."""

from collections import deque

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/11_grafos/exercicio_06.py")
Node = sol.Node
clonar_grafo = sol.clonar_grafo


def montar_grafo_nos(adj: dict[int, list[int]]):
    if not adj:
        return None
    nos = {val: Node(val) for val in adj}
    for val, vizinhos in adj.items():
        nos[val].neighbors = [nos[v] for v in vizinhos]
    primeiro = min(adj)
    return nos[primeiro]


def extrair_estrutura_e_ids(raiz) -> tuple[dict[int, list[int]], set[int]]:
    if raiz is None:
        return {}, set()
    estrutura: dict[int, list[int]] = {}
    ids: set[int] = set()
    fila = deque([raiz])
    visitados = {id(raiz)}
    while fila:
        atual = fila.popleft()
        ids.add(id(atual))
        estrutura[atual.val] = [v.val for v in atual.neighbors]
        for v in atual.neighbors:
            if id(v) not in visitados:
                visitados.add(id(v))
                fila.append(v)
    return estrutura, ids


def verificar_clone(original, copia) -> bool:
    if original is None:
        return copia is None
    if copia is None:
        return False
    est_orig, ids_orig = extrair_estrutura_e_ids(original)
    est_copia, ids_copia = extrair_estrutura_e_ids(copia)
    return est_orig == est_copia and ids_orig.isdisjoint(ids_copia)


iniciar(
    arquivo_fonte="exercicios/11_grafos/exercicio_06.py",
    limite_ccn=8,
    metodos=["clonar_grafo"],
    modo="fundamentos",
)

resultado("grafo vazio", True, clonar_grafo(None) is None)

isolado = Node(1)
resultado("vertice isolado copia profunda", True, verificar_clone(isolado, clonar_grafo(isolado)))

par = montar_grafo_nos({1: [2], 2: [1]})
resultado("dois nos conectados", True, verificar_clone(par, clonar_grafo(par)))

quadrado = montar_grafo_nos({1: [2, 4], 2: [1, 3], 3: [2, 4], 4: [1, 3]})
clone_quadrado = clonar_grafo(quadrado)
resultado("exemplo leetcode 133 ciclo de 4 nos", True, verificar_clone(quadrado, clone_quadrado))

# Mutação no clone não afeta original
clone_quadrado.val = 999
resultado("mutar clone nao altera original", 1, quadrado.val)

triangulo = montar_grafo_nos({1: [2, 3], 2: [1, 3], 3: [1, 2]})
resultado("grafo completo K3", True, verificar_clone(triangulo, clonar_grafo(triangulo)))

auto_laco = montar_grafo_nos({1: [1]})
resultado("auto laco unico", True, verificar_clone(auto_laco, clonar_grafo(auto_laco)))

auto_laco_misto = montar_grafo_nos({1: [1, 2], 2: [1, 2]})
resultado(
    "auto laco com vizinho",
    True,
    verificar_clone(auto_laco_misto, clonar_grafo(auto_laco_misto)),
)

estrela = montar_grafo_nos({1: [2, 3, 4, 5], 2: [1], 3: [1], 4: [1], 5: [1]})
resultado("grafo estrela", True, verificar_clone(estrela, clonar_grafo(estrela)))

cadeia = montar_grafo_nos({1: [2], 2: [1, 3], 3: [2, 4], 4: [3, 5], 5: [4]})
resultado("cadeia linear 5 nos", True, verificar_clone(cadeia, clonar_grafo(cadeia)))

completo_k4 = montar_grafo_nos(
    {1: [2, 3, 4], 2: [1, 3, 4], 3: [1, 2, 4], 4: [1, 2, 3]}
)
resultado("grafo completo K4", True, verificar_clone(completo_k4, clonar_grafo(completo_k4)))


def montar_anel(n: int):
    adj = {i: [(i - 1) % n, (i + 1) % n] for i in range(n)}
    return montar_grafo_nos(adj)


anel_peq = montar_anel(500)
anel_grd = montar_anel(5_000)
escala("n=500", 500, lambda: clonar_grafo(anel_peq))
escala("n=5000", 5_000, lambda: clonar_grafo(anel_grd))

finalizar()
