"""Testes do Exercício 11 — A Balança das Letras."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_11.py")
letra_mais_frequente = sol.letra_mais_frequente

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_11.py",
    limite_ccn=7,
    metodos=["letra_mais_frequente"],
    modo="fundamentos",
)

resultado("texto vazio", ("", 0), letra_mais_frequente(""))
resultado("apenas espacos", ("", 0), letra_mais_frequente("     "))
resultado("apenas digitos e simbolos", ("", 0), letra_mais_frequente("12345 !@#$%"))
resultado("uma letra minuscula", ("a", 1), letra_mais_frequente("a"))
resultado("uma letra maiuscula", ("z", 1), letra_mais_frequente("Z"))
resultado("banana", ("a", 3), letra_mais_frequente("Banana"))
resultado("empate alfabetico AbBa", ("a", 2), letra_mais_frequente("AbBa"))
resultado("empate alfabetico zzzAAA", ("a", 3), letra_mais_frequente("zzzAAA"))
resultado("todos iguais", ("m", 6), letra_mais_frequente("mmMMmm"))
resultado("mistura com pontuacao e digitos", ("e", 6), letra_mais_frequente("100% Escr1ba! Ele escreve."))
resultado("sem empate letra z vence", ("z", 4), letra_mais_frequente("aabbcczzzz"))
resultado("todas distintas desempata em a", ("a", 1), letra_mais_frequente("zyxwvutsrqponmlkjihgfedcba"))
resultado("espacos nas bordas", ("o", 2), letra_mais_frequente("   bolo   "))
resultado("sem letra a", ("c", 2), letra_mais_frequente("bccd"))
resultado("cem letras repetidas", ("k", 100), letra_mais_frequente("kK" * 50))

pequeno = "Abc123! " * 250
grande = "Abc123! " * 2_500
escala("n=2000", 2_000, lambda: letra_mais_frequente(pequeno))
escala("n=20000", 20_000, lambda: letra_mais_frequente(grande))

finalizar()
