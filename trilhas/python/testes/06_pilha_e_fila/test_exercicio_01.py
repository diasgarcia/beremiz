"""Testes do Exercício 01 — O Escriba e a Pilha de Pergaminhos."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/06_pilha_e_fila/exercicio_01.py")
simular_pilha = sol.simular_pilha

iniciar(
    arquivo_fonte="exercicios/06_pilha_e_fila/exercicio_01.py",
    limite_ccn=7,
    metodos=["simular_pilha"],
    modo="fundamentos",
)

resultado("entrada vazia", [], simular_pilha([]))
resultado("peek em pilha vazia", [None], simular_pilha(["PEEK"]))
resultado("pop e peek em pilha vazia", [None, None], simular_pilha(["POP", "PEEK", "POP", "PEEK"]))
resultado(
    "lifo basico",
    [20, 10],
    simular_pilha(["PUSH 10", "PUSH 20", "PEEK", "POP", "PEEK"]),
)
resultado(
    "esvaziar e preencher novamente",
    [None, 7],
    simular_pilha(["PUSH -5", "POP", "PEEK", "PUSH 7", "PEEK"]),
)
resultado(
    "apenas empilhamentos sem peek",
    [],
    simular_pilha(["PUSH 1", "PUSH 2", "PUSH 3"]),
)
resultado(
    "valores duplicados e zero",
    [0, 0, 5, 5],
    simular_pilha(["PUSH 5", "PUSH 0", "PEEK", "PUSH 0", "PEEK", "POP", "POP", "PEEK", "PEEK"]),
)
resultado(
    "valores extremos negativos e grandes",
    [10**9, -(10**9), None],
    simular_pilha(["PUSH -1000000000", "PUSH 1000000000", "PEEK", "POP", "PEEK", "POP", "PEEK"]),
)
resultado(
    "multiplos pops alem do limite",
    [42, None],
    simular_pilha(["PUSH 42", "PEEK", "POP", "POP", "POP", "PEEK"]),
)

original = ["PUSH 1", "PEEK", "POP"]
resultado("entrada preservada", [1], simular_pilha(original))
resultado("lista original intacta", ["PUSH 1", "PEEK", "POP"], original)

cmds_pequenos = [f"PUSH {i}" if i % 3 != 2 else "POP" for i in range(2_000)] + ["PEEK"]
cmds_grandes = [f"PUSH {i}" if i % 3 != 2 else "POP" for i in range(20_000)] + ["PEEK"]
escala("n=2000", 2_000, lambda: simular_pilha(cmds_pequenos))
escala("n=20000", 20_000, lambda: simular_pilha(cmds_grandes))

finalizar()
