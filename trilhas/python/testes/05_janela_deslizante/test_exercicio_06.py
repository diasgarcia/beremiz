"""Testes do Exercício 06 — Longest Substring Without Repeating Characters (LeetCode 3)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/05_janela_deslizante/exercicio_06.py")
length_of_longest_substring = sol.length_of_longest_substring

iniciar(
    arquivo_fonte="exercicios/05_janela_deslizante/exercicio_06.py",
    limite_ccn=7,
    metodos=["length_of_longest_substring"],
    modo="fundamentos",
)

resultado("entrada vazia", 0, length_of_longest_substring(""))
resultado("um caractere", 1, length_of_longest_substring("a"))
resultado("exemplo 1 do LeetCode", 3, length_of_longest_substring("abcabcbb"))
resultado("exemplo 2 do LeetCode todos iguais", 1, length_of_longest_substring("bbbbb"))
resultado("exemplo 3 do LeetCode", 3, length_of_longest_substring("pwwkew"))
resultado("todos caracteres unicos", 6, length_of_longest_substring("abcdef"))
resultado("armadilha esq nao pode retroceder abba", 2, length_of_longest_substring("abba"))
resultado("resposta encostada no final", 5, length_of_longest_substring("aabbcdef"))
resultado("resposta no inicio", 4, length_of_longest_substring("abcdcc"))
resultado("espacos e simbolos", 5, length_of_longest_substring("a b!c a"))
resultado("maiusculas e minusculas distintas", 4, length_of_longest_substring("aAbB"))

texto_pequeno = ("abcdefghij" * 200)
texto_grande = ("abcdefghij" * 2_000)
escala("n=2000", 2_000, lambda: length_of_longest_substring(texto_pequeno))
escala("n=20000", 20_000, lambda: length_of_longest_substring(texto_grande))

finalizar()
