"""Testes do Exercício 08 — Daily Temperatures (LeetCode 739)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/06_pilha_e_fila/exercicio_08.py")
daily_temperatures = sol.daily_temperatures

iniciar(
    arquivo_fonte="exercicios/06_pilha_e_fila/exercicio_08.py",
    limite_ccn=6,
    metodos=["daily_temperatures"],
    modo="fundamentos",
)

resultado("entrada vazia", [], daily_temperatures([]))
resultado("um unico dia", [0], daily_temperatures([70]))
resultado(
    "exemplo 1 do LeetCode",
    [1, 1, 4, 2, 1, 1, 0, 0],
    daily_temperatures([73, 74, 75, 71, 69, 72, 76, 73]),
)
resultado(
    "exemplo 2 do LeetCode",
    [1, 1, 1, 0],
    daily_temperatures([30, 40, 50, 60]),
)
resultado(
    "exemplo 3 do LeetCode",
    [1, 1, 0],
    daily_temperatures([30, 60, 90]),
)
resultado("estritamente decrescente", [0, 0, 0, 0], daily_temperatures([80, 70, 60, 50]))
resultado("temperaturas todas iguais", [0, 0, 0, 0], daily_temperatures([55, 55, 55, 55]))
resultado("calor apenas no ultimo dia", [4, 3, 2, 1, 0], daily_temperatures([50, 50, 50, 50, 90]))
resultado("queda seguida de recuperacao", [0, 3, 2, 1, 0], daily_temperatures([90, 60, 55, 50, 70]))

original = [73, 74, 75, 71]
resultado("entrada preservada", [1, 1, 0, 0], daily_temperatures(original))
resultado("lista original intacta", [73, 74, 75, 71], original)

temps_pequenas = [30 + (i * 17) % 70 for i in range(2_000)]
temps_grandes = [30 + (i * 17) % 70 for i in range(20_000)]
escala("n=2000", 2_000, lambda: daily_temperatures(temps_pequenas))
escala("n=20000", 20_000, lambda: daily_temperatures(temps_grandes))

finalizar()
