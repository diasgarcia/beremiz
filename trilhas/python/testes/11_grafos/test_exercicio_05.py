"""Testes do Exercício 05 — Boss LeetCode #200: Número de Ilhas."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/11_grafos/exercicio_05.py")
contar_ilhas = sol.contar_ilhas

iniciar(
    arquivo_fonte="exercicios/11_grafos/exercicio_05.py",
    limite_ccn=10,
    metodos=["contar_ilhas", "_marcar_ilha"],
    modo="fundamentos",
)

resultado("grid vazio", 0, contar_ilhas([]))
resultado("grid linha vazia", 0, contar_ilhas([[]]))
resultado("grid 1x1 agua", 0, contar_ilhas([["0"]]))
resultado("grid 1x1 terra", 1, contar_ilhas([["1"]]))
resultado(
    "grid tudo agua",
    0,
    contar_ilhas([["0", "0", "0"], ["0", "0", "0"]]),
)
resultado(
    "grid tudo terra",
    1,
    contar_ilhas([["1", "1", "1"], ["1", "1", "1"]]),
)

grid_exemplo = [
    ["1", "1", "0", "0", "0"],
    ["1", "1", "0", "0", "0"],
    ["0", "0", "1", "0", "0"],
    ["0", "0", "0", "1", "1"],
]
copia_controle = [linha[:] for linha in grid_exemplo]
resultado("exemplo leetcode 200 tres ilhas", 3, contar_ilhas(grid_exemplo))
resultado("grid original preservado", copia_controle, grid_exemplo)

resultado(
    "diagonais nao conectam ilhas",
    3,
    contar_ilhas(
        [
            ["1", "0", "0"],
            ["0", "1", "0"],
            ["0", "0", "1"],
        ]
    ),
)
resultado(
    "ilha em formato U conectada pela base",
    1,
    contar_ilhas(
        [
            ["1", "0", "1"],
            ["1", "0", "1"],
            ["1", "1", "1"],
        ]
    ),
)
resultado(
    "tabuleiro xadrez 3x3",
    5,
    contar_ilhas(
        [
            ["1", "0", "1"],
            ["0", "1", "0"],
            ["1", "0", "1"],
        ]
    ),
)
resultado(
    "uma unica linha com varias ilhas",
    3,
    contar_ilhas([["1", "0", "1", "1", "0", "1"]]),
)


def montar_grid_escala(lado: int) -> list[list[str]]:
    return [
        ["1" if (r + c) % 3 != 0 else "0" for c in range(lado)]
        for r in range(lado)
    ]


grid_peq = montar_grid_escala(25)  # 625 células
grid_grd = montar_grid_escala(80)  # 6400 células
escala("n=625", 625, lambda: contar_ilhas([linha[:] for linha in grid_peq]))
escala("n=6400", 6_400, lambda: contar_ilhas([linha[:] for linha in grid_grd]))

finalizar()
