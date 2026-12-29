"""Testes do Exercício 02 — Raiz Inteira pelo Meio do Caminho."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/07_busca_binaria/exercicio_02.py")
raiz_inteira = sol.raiz_inteira

iniciar(
    arquivo_fonte="exercicios/07_busca_binaria/exercicio_02.py",
    limite_ccn=7,
    metodos=["raiz_inteira"],
    modo="fundamentos",
)

resultado("zero", 0, raiz_inteira(0))
resultado("um", 1, raiz_inteira(1))
resultado("dois", 1, raiz_inteira(2))
resultado("tres", 1, raiz_inteira(3))
resultado("quatro quadrado perfeito", 2, raiz_inteira(4))
resultado("oito nao perfeito", 2, raiz_inteira(8))
resultado("nove quadrado perfeito", 3, raiz_inteira(9))
resultado("quinze logo antes de 16", 3, raiz_inteira(15))
resultado("dezesseis quadrado perfeito", 4, raiz_inteira(16))
resultado("numero medio", 316, raiz_inteira(100_000))
resultado("limite grande 10^18 exato", 10**9, raiz_inteira(10**18))
resultado("limite grande logo abaixo de 10^18", 10**9 - 1, raiz_inteira(10**18 - 1))

escala("x=10^9", 1_000, lambda: raiz_inteira(10**9))
escala("x=10^18", 10_000, lambda: raiz_inteira(10**18))

finalizar()
