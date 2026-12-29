"""Testes do Exercício 09 — O Selo Comum dos Manuscritos."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_09.py")
comprimento_prefixo_comum = sol.comprimento_prefixo_comum

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_09.py",
    limite_ccn=7,
    metodos=["comprimento_prefixo_comum"],
    modo="fundamentos",
)

resultado("lista vazia", 0, comprimento_prefixo_comum([]))
resultado("uma palavra vazia", 0, comprimento_prefixo_comum([""]))
resultado("uma palavra", 10, comprimento_prefixo_comum(["manuscrito"]))
resultado("duas palavras iguais", 5, comprimento_prefixo_comum(["letra", "letra"]))
resultado("tres palavras iguais", 4, comprimento_prefixo_comum(["aaaa", "aaaa", "aaaa"]))
resultado("flor floresta fluxo", 2, comprimento_prefixo_comum(["flor", "floresta", "fluxo"]))
resultado("casa carro cama", 2, comprimento_prefixo_comum(["casa", "carro", "cama"]))
resultado("sem prefixo comum", 0, comprimento_prefixo_comum(["sol", "lua"]))
resultado("primeira menor que as outras", 3, comprimento_prefixo_comum(["pre", "prefixo", "preparo"]))
resultado("menor palavra no fim", 2, comprimento_prefixo_comum(["prefixo", "preparo", "pr"]))
resultado("palavra vazia no meio", 0, comprimento_prefixo_comum(["abc", "", "abd"]))
resultado("caixa sensivel", 0, comprimento_prefixo_comum(["Casa", "casa"]))
resultado("espacos como prefixo", 2, comprimento_prefixo_comum(["  abc", "  def"]))
resultado("pontuacao e digitos", 4, comprimento_prefixo_comum(["v1.2-a", "v1.2-b", "v1.2x"]))
resultado("um caractere igual", 1, comprimento_prefixo_comum(["a", "ab", "abc"]))
resultado("um caractere diferente", 0, comprimento_prefixo_comum(["a", "b", "a"]))

entrada = ["alfa", "algoritmo", "almanaque"]
resultado("preserva lista de entrada", 2, comprimento_prefixo_comum(entrada))
resultado("entrada intacta", ["alfa", "algoritmo", "almanaque"], entrada)

pequeno = ["prefixo_" + str(i) for i in range(200)]
grande = ["prefixo_" + str(i) for i in range(2_000)]
escala("n=200", 200, lambda: comprimento_prefixo_comum(pequeno))
escala("n=2000", 2_000, lambda: comprimento_prefixo_comum(grande))

finalizar()
