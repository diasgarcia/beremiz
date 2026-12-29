"""Testes do Exercício 09 — A Janela da Fonte."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/06_pilha_e_fila/exercicio_09.py")
contar_requisicoes_recentes = sol.contar_requisicoes_recentes

iniciar(
    arquivo_fonte="exercicios/06_pilha_e_fila/exercicio_09.py",
    limite_ccn=6,
    metodos=["contar_requisicoes_recentes"],
    modo="fundamentos",
)

resultado("entrada vazia", [], contar_requisicoes_recentes([], 3000))
resultado("uma requisicao", [1], contar_requisicoes_recentes([100], 3000))
resultado(
    "exemplo classico janela 3000",
    [1, 2, 3, 3],
    contar_requisicoes_recentes([1, 100, 3001, 3002], 3000),
)
resultado("fronteira exata inclusiva", [1, 2, 2], contar_requisicoes_recentes([0, 10, 20], 10))
resultado("janela zero com duplicados", [1, 2, 3, 1], contar_requisicoes_recentes([5, 5, 5, 6], 0))
resultado("todas fora da janela anterior", [1, 1, 1, 1], contar_requisicoes_recentes([10, 20, 30, 40], 5))
resultado("todas dentro da janela", [1, 2, 3, 4], contar_requisicoes_recentes([1, 2, 3, 4], 100))
resultado("salto grande limpa toda a fila", [1, 2, 3, 1, 2], contar_requisicoes_recentes([1, 2, 3, 1000, 1005], 10))
resultado("timestamps grandes", [1, 2, 1], contar_requisicoes_recentes([10**9 - 5, 10**9, 10**9 + 10], 5))

original = [1, 100, 3001]
resultado("entrada preservada", [1, 2, 3], contar_requisicoes_recentes(original, 3000))
resultado("lista original intacta", [1, 100, 3001], original)

tempos_pequenos = [i * 10 for i in range(2_000)]
tempos_grandes = [i * 10 for i in range(20_000)]
escala("n=2000", 2_000, lambda: contar_requisicoes_recentes(tempos_pequenos, 500))
escala("n=20000", 20_000, lambda: contar_requisicoes_recentes(tempos_grandes, 500))

finalizar()
