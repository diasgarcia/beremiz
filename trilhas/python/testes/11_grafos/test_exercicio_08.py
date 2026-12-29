"""Testes do Exercício 08 — Boss LeetCode #207: Cronograma de Cursos (Detecção de Ciclo)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/11_grafos/exercicio_08.py")
pode_concluir_cursos = sol.pode_concluir_cursos

iniciar(
    arquivo_fonte="exercicios/11_grafos/exercicio_08.py",
    limite_ccn=8,
    metodos=["pode_concluir_cursos", "_montar_dependencias"],
    modo="fundamentos",
)

resultado("zero cursos", True, pode_concluir_cursos(0, []))
resultado("um curso sem pre requisito", True, pode_concluir_cursos(1, []))
resultado("varios cursos isolados sem dependencias", True, pode_concluir_cursos(5, []))
resultado("dois cursos sem ciclo", True, pode_concluir_cursos(2, [(1, 0)]))
resultado("dependencia circular direta", False, pode_concluir_cursos(2, [(1, 0), (0, 1)]))
resultado("auto laco curso depende de si mesmo", False, pode_concluir_cursos(1, [(0, 0)]))
resultado(
    "cadeia linear sem ciclo",
    True,
    pode_concluir_cursos(4, [(1, 0), (2, 1), (3, 2)]),
)
resultado(
    "diamante aciclico valido",
    True,
    pode_concluir_cursos(4, [(1, 0), (2, 0), (3, 1), (3, 2)]),
)
resultado(
    "ciclo escondido em componente desconexo",
    False,
    pode_concluir_cursos(5, [(1, 0), (3, 2), (4, 3), (2, 4)]),
)
resultado(
    "componentes desconexos todos aciclicos",
    True,
    pode_concluir_cursos(6, [(1, 0), (2, 1), (4, 3), (5, 3)]),
)
resultado(
    "ciclo apos prefixo valido",
    False,
    pode_concluir_cursos(4, [(1, 0), (2, 1), (3, 2), (1, 3)]),
)

deps_peq = [(i + 1, i) for i in range(999)]
deps_grd = [(i + 1, i) for i in range(9_999)]
escala("n=1000", 1_000, lambda: pode_concluir_cursos(1_000, deps_peq))
escala("n=10000", 10_000, lambda: pode_concluir_cursos(10_000, deps_grd))

finalizar()
