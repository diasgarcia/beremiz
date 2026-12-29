"""Testes do Exercício 03 — O Espelho do Manuscrito."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_03.py")
inverter_e_palindromo = sol.inverter_e_palindromo

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_03.py",
    limite_ccn=6,
    metodos=["inverter_e_palindromo"],
    modo="fundamentos",
)

resultado("texto vazio", ("", True), inverter_e_palindromo(""))
resultado("um caractere", ("a", True), inverter_e_palindromo("a"))
resultado("dois caracteres diferentes", ("ba", False), inverter_e_palindromo("ab"))
resultado("dois caracteres iguais", ("aa", True), inverter_e_palindromo("aa"))
resultado("arara", ("arara", True), inverter_e_palindromo("arara"))
resultado("Arara com maiuscula", ("ararA", False), inverter_e_palindromo("Arara"))
resultado("Caravana", ("anavaraC", False), inverter_e_palindromo("Caravana"))
resultado("abcba", ("abcba", True), inverter_e_palindromo("abcba"))
resultado("abcdba", ("abdcba", False), inverter_e_palindromo("abcdba"))
resultado("abccba", ("abccba", True), inverter_e_palindromo("abccba"))
resultado("abcdef", ("fedcba", False), inverter_e_palindromo("abcdef"))
resultado("12321", ("12321", True), inverter_e_palindromo("12321"))
resultado("12345", ("54321", False), inverter_e_palindromo("12345"))
resultado("espacos palindromo", ("a b a", True), inverter_e_palindromo("a b a"))
resultado("espacos nao palindromo", ("a ba", False), inverter_e_palindromo("ab a"))
resultado("todos iguais", ("zzzz", True), inverter_e_palindromo("zzzz"))
resultado("banana", ("ananab", False), inverter_e_palindromo("banana"))

texto_pequeno = "Ab3! " * 400
texto_grande = "Ab3! " * 4000
escala("n=2000", 2_000, lambda: inverter_e_palindromo(texto_pequeno))
escala("n=20000", 20_000, lambda: inverter_e_palindromo(texto_grande))

finalizar()
