"""Testes do Exercício 09 — A Capacidade Mínima da Caravana."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/07_busca_binaria/exercicio_09.py")
capacidade_minima_envio = sol.capacidade_minima_envio

iniciar(
    arquivo_fonte="exercicios/07_busca_binaria/exercicio_09.py",
    limite_ccn=6,
    metodos=["capacidade_minima_envio"],
    modo="fundamentos",
)

resultado("array vazio", 0, capacidade_minima_envio([], 3))
resultado("unico pacote", 10, capacidade_minima_envio([10], 1))
resultado("unico pacote com muitos dias", 10, capacidade_minima_envio([10], 5))
resultado("dois pacotes em um dia", 15, capacidade_minima_envio([7, 8], 1))
resultado("dois pacotes em dois dias", 8, capacidade_minima_envio([7, 8], 2))
resultado("exemplo classico 1 a 10 em 5 dias", 15, capacidade_minima_envio([1, 2, 3, 4, 5, 6, 7, 8, 9, 10], 5))
resultado("exemplo 2", 6, capacidade_minima_envio([3, 2, 2, 4, 1, 4], 3))
resultado("exemplo 3", 3, capacidade_minima_envio([1, 2, 3, 1, 1], 4))
resultado("todos pesos iguais", 10, capacidade_minima_envio([5, 5, 5, 5], 2))
resultado("um pacote domina a capacidade", 100, capacidade_minima_envio([1, 1, 100, 1, 1], 3))
resultado("dias igual ao numero de pacotes", 9, capacidade_minima_envio([4, 9, 2, 5], 4))

original = [3, 2, 2, 4, 1, 4]
resultado("entrada preservada", 6, capacidade_minima_envio(original, 3))
resultado("lista original intacta", [3, 2, 2, 4, 1, 4], original)

pesos_pequenos = [(i % 20) + 1 for i in range(500)]
pesos_grandes = [(i % 20) + 1 for i in range(5_000)]
escala("n=500", 500, lambda: capacidade_minima_envio(pesos_pequenos, 50))
escala("n=5000", 5_000, lambda: capacidade_minima_envio(pesos_grandes, 50))

finalizar()
