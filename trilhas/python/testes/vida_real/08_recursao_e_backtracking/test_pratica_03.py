"""Testes da Prática 03 — Alocação de Horários sem Conflitos."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/08_recursao_e_backtracking/pratica_03.py")
alocar_horarios_sem_conflito = sol.alocar_horarios_sem_conflito

iniciar(
    arquivo_fonte="vida_real/08_recursao_e_backtracking/pratica_03.py",
    limite_ccn=7,
    metodos=["alocar_horarios_sem_conflito", "_montar_grafo_conflitos", "_conflita"],
    modo="vida_real",
)

resultado("sem tarefas", {}, alocar_horarios_sem_conflito([], {}, []))
resultado(
    "tarefa unica",
    {"A": "09h"},
    alocar_horarios_sem_conflito(["A"], {"A": ["09h", "10h"]}, []),
)
resultado(
    "tarefa sem opcoes",
    None,
    alocar_horarios_sem_conflito(["A"], {"A": []}, []),
)
resultado(
    "duas tarefas sem conflito",
    {"A": "09h", "B": "09h"},
    alocar_horarios_sem_conflito(["A", "B"], {"A": ["09h"], "B": ["09h"]}, []),
)
resultado(
    "duas tarefas com conflito resolvidas",
    {"A": "09h", "B": "10h"},
    alocar_horarios_sem_conflito(
        ["A", "B"],
        {"A": ["09h", "10h"], "B": ["09h", "10h"]},
        [("A", "B")],
    ),
)
resultado(
    "conflito impossivel",
    None,
    alocar_horarios_sem_conflito(
        ["A", "B"],
        {"A": ["09h"], "B": ["09h"]},
        [("A", "B")],
    ),
)
resultado(
    "triangulo de conflitos precisa backtracking",
    {"A": "09h", "B": "10h", "C": "11h"},
    alocar_horarios_sem_conflito(
        ["A", "B", "C"],
        {"A": ["09h", "10h"], "B": ["09h", "10h"], "C": ["09h", "10h", "11h"]},
        [("A", "B"), ("B", "C"), ("A", "C")],
    ),
)
resultado(
    "triangulo impossivel com duas cores",
    None,
    alocar_horarios_sem_conflito(
        ["A", "B", "C"],
        {"A": ["09h", "10h"], "B": ["09h", "10h"], "C": ["09h", "10h"]},
        [("A", "B"), ("B", "C"), ("A", "C")],
    ),
)
resultado(
    "backtracking desfaz primeira escolha de A",
    {"A": "10h", "B": "09h", "C": "09h"},
    alocar_horarios_sem_conflito(
        ["A", "B", "C"],
        {"A": ["09h", "10h"], "B": ["09h"], "C": ["09h"]},
        [("A", "B"), ("A", "C")],
    ),
)

tarefas_p = [f"T{i}" for i in range(6)]
opcoes_p = {t: ["09h", "10h", "11h"] for t in tarefas_p}
conflitos_p = [(f"T{i}", f"T{i + 1}") for i in range(5)]

tarefas_g = [f"T{i}" for i in range(12)]
opcoes_g = {t: ["09h", "10h", "11h"] for t in tarefas_g}
conflitos_g = [(f"T{i}", f"T{i + 1}") for i in range(11)]

escala("n=6", 6, lambda: alocar_horarios_sem_conflito(tarefas_p, opcoes_p, conflitos_p))
escala("n=12", 12, lambda: alocar_horarios_sem_conflito(tarefas_g, opcoes_g, conflitos_g))

finalizar()
