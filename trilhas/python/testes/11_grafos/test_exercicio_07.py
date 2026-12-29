"""Testes do Exercício 07 — Boss LeetCode #994: Laranjas Podres (BFS Multi-Origem)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/11_grafos/exercicio_07.py")
tempo_apodrecimento = sol.tempo_apodrecimento

iniciar(
    arquivo_fonte="exercicios/11_grafos/exercicio_07.py",
    limite_ccn=10,
    metodos=["tempo_apodrecimento", "_inicializar_fila", "_expandir_minuto"],
    modo="fundamentos",
)

resultado("grid vazio", 0, tempo_apodrecimento([]))
resultado("grid 1x1 vazio", 0, tempo_apodrecimento([[0]]))
resultado("grid 1x1 apenas podre", 0, tempo_apodrecimento([[2]]))
resultado("grid 1x1 apenas fresca inalcancavel", -1, tempo_apodrecimento([[1]]))
resultado("sem frescas apenas vazias e podres", 0, tempo_apodrecimento([[0, 2], [2, 0]]))

exemplo_1 = [[2, 1, 1], [1, 1, 0], [0, 1, 1]]
copia_controle = [linha[:] for linha in exemplo_1]
resultado("exemplo leetcode 994 quatro minutos", 4, tempo_apodrecimento(exemplo_1))
resultado("grid original preservado", copia_controle, exemplo_1)

resultado(
    "fresca isolada no canto inalcancavel",
    -1,
    tempo_apodrecimento([[2, 1, 1], [0, 1, 1], [1, 0, 1]]),
)
resultado(
    "multiplas origens aceleram contaminacao",
    2,
    tempo_apodrecimento(
        [
            [2, 1, 1, 1, 2],
        ]
    ),
)
resultado(
    "multiplas origens nos quatro cantos",
    2,
    tempo_apodrecimento(
        [
            [2, 1, 2],
            [1, 1, 1],
            [2, 1, 2],
        ]
    ),
)
resultado(
    "apenas frescas sem nenhuma podre",
    -1,
    tempo_apodrecimento([[1, 1], [1, 1]]),
)
resultado(
    "duas regioes uma sem podre",
    -1,
    tempo_apodrecimento(
        [
            [2, 1, 0, 1],
            [1, 1, 0, 1],
        ]
    ),
)


def montar_grid_escala(lado: int) -> list[list[int]]:
    grid = [[1] * lado for _ in range(lado)]
    grid[0][0] = 2
    grid[lado - 1][lado - 1] = 2
    return grid


grid_peq = montar_grid_escala(25)  # 625 células
grid_grd = montar_grid_escala(80)  # 6400 células
escala("n=625", 625, lambda: tempo_apodrecimento([linha[:] for linha in grid_peq]))
escala("n=6400", 6_400, lambda: tempo_apodrecimento([linha[:] for linha in grid_grd]))

finalizar()
