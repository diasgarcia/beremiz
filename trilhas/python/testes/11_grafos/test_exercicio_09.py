"""Testes do Exercício 09 — Ordenação Topológica Completa (Algoritmo de Kahn)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/11_grafos/exercicio_09.py")
ordem_topologica = sol.ordem_topologica


def eh_ordem_valida(
    num_tarefas: int,
    dependencias: list[tuple[int, int]],
    ordem: list[int],
) -> bool:
    if len(ordem) != num_tarefas:
        return False
    if set(ordem) != set(range(num_tarefas)):
        return False
    posicao = {tarefa: idx for idx, tarefa in enumerate(ordem)}
    return all(posicao[pre] < posicao[tarefa] for tarefa, pre in dependencias)


iniciar(
    arquivo_fonte="exercicios/11_grafos/exercicio_09.py",
    limite_ccn=8,
    metodos=["ordem_topologica", "_construir_grafo_dependencias"],
    modo="fundamentos",
)

resultado("grafo vazio", [], ordem_topologica(0, []))
resultado("uma tarefa isolada", [0], ordem_topologica(1, []))

sem_deps = ordem_topologica(4, [])
resultado("quatro tarefas sem dependencias valida", True, eh_ordem_valida(4, [], sem_deps))

resultado("dois nos ordem unica", [0, 1], ordem_topologica(2, [(1, 0)]))
resultado("cadeia invertida ordem unica", [3, 2, 1, 0], ordem_topologica(4, [(0, 1), (1, 2), (2, 3)]))

deps_diamante = [(1, 0), (2, 0), (3, 1), (3, 2)]
resultado(
    "diamante aciclico ordem valida",
    True,
    eh_ordem_valida(4, deps_diamante, ordem_topologica(4, deps_diamante)),
)

deps_desconexos = [(1, 0), (4, 3), (5, 4)]
resultado(
    "componentes desconexos com vertice isolado",
    True,
    eh_ordem_valida(6, deps_desconexos, ordem_topologica(6, deps_desconexos)),
)

resultado("ciclo simples retorna vazio", [], ordem_topologica(2, [(1, 0), (0, 1)]))
resultado("auto laco retorna vazio", [], ordem_topologica(3, [(1, 1)]))
resultado(
    "ciclo em subcomponente retorna vazio",
    [],
    ordem_topologica(5, [(1, 0), (2, 3), (3, 4), (4, 2)]),
)

deps_complexo = [(1, 0), (2, 0), (3, 1), (4, 1), (4, 2), (5, 3), (5, 4)]
resultado(
    "dag em camadas ordem valida",
    True,
    eh_ordem_valida(6, deps_complexo, ordem_topologica(6, deps_complexo)),
)

deps_peq = [(i + 1, i) for i in range(999)]
deps_grd = [(i + 1, i) for i in range(9_999)]
escala("n=1000", 1_000, lambda: ordem_topologica(1_000, deps_peq))
escala("n=10000", 10_000, lambda: ordem_topologica(10_000, deps_grd))

finalizar()
