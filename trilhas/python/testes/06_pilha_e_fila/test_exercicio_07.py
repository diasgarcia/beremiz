"""Testes do Exercício 07 — O Próximo Monte Mais Alto."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/06_pilha_e_fila/exercicio_07.py")
proximo_maior = sol.proximo_maior

iniciar(
    arquivo_fonte="exercicios/06_pilha_e_fila/exercicio_07.py",
    limite_ccn=6,
    metodos=["proximo_maior"],
    modo="fundamentos",
)

resultado("entrada vazia", [], proximo_maior([]))
resultado("unico elemento", [-1], proximo_maior([5]))
resultado("exemplo classico", [4, 2, 4, -1, -1], proximo_maior([2, 1, 2, 4, 3]))
resultado("estritamente crescente", [2, 3, 4, -1], proximo_maior([1, 2, 3, 4]))
resultado("estritamente decrescente", [-1, -1, -1, -1], proximo_maior([4, 3, 2, 1]))
resultado("todos iguais", [-1, -1, -1], proximo_maior([5, 5, 5]))
resultado("negativos crescentes", [-3, -1, 0, -1], proximo_maior([-5, -3, -1, 0]))
resultado("vale no meio", [10, 3, 10, -1], proximo_maior([5, 2, 3, 10]))
resultado("duplicados antes de pico", [8, 8, 8, -1, -1], proximo_maior([4, 4, 4, 8, 2]))
resultado("alternado", [5, 6, 6, 7, 7, -1], proximo_maior([1, 5, 2, 6, 3, 7]))

original = [2, 1, 2, 4, 3]
resultado("entrada preservada", [4, 2, 4, -1, -1], proximo_maior(original))
resultado("lista original intacta", [2, 1, 2, 4, 3], original)

dados_pequenos = [(i * 31) % 1000 for i in range(2_000)]
dados_grandes = [(i * 31) % 1000 for i in range(20_000)]
escala("n=2000", 2_000, lambda: proximo_maior(dados_pequenos))
escala("n=20000", 20_000, lambda: proximo_maior(dados_grandes))

finalizar()
