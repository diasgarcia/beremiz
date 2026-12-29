"""Testes do Exercício 07 — As Palavras do Manuscrito."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_07.py")
normalizar_e_contar = sol.normalizar_e_contar

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_07.py",
    limite_ccn=7,
    metodos=["normalizar_e_contar"],
    modo="fundamentos",
)

resultado("texto vazio", ("", 0), normalizar_e_contar(""))
resultado("apenas espacos", ("", 0), normalizar_e_contar("   "))
resultado("um caractere", ("a", 1), normalizar_e_contar("a"))
resultado("um espaco so", ("", 0), normalizar_e_contar(" "))
resultado("espacos nas bordas", ("Caravana", 1), normalizar_e_contar("  Caravana  "))
resultado(
    "O Homem que Calculava",
    ("O Homem que Calculava", 4),
    normalizar_e_contar("O   Homem   que   Calculava"),
)
resultado(
    "multiplos espacos entre duas", ("a b", 2), normalizar_e_contar("  a   b  ")
)
resultado("Ola, mundo!", ("Ola, mundo!", 2), normalizar_e_contar("Ola, mundo!"))
resultado(
    "pontuacao e simbolos", ("... ---", 2), normalizar_e_contar("  ...   ---  ")
)
resultado("caixa mista", ("A b C", 3), normalizar_e_contar("A   b   C"))
resultado("x x x", ("x x x", 3), normalizar_e_contar("x x x"))
resultado("sem espacos", ("Caravana", 1), normalizar_e_contar("Caravana"))
resultado("espaco no inicio", ("abc", 1), normalizar_e_contar("   abc"))
resultado("espaco no fim", ("abc", 1), normalizar_e_contar("abc   "))
resultado("um espaco entre letras", ("a b", 2), normalizar_e_contar("a b"))
resultado(
    "muitos espacos entre palavras",
    ("a b", 2),
    normalizar_e_contar("a" + " " * 10 + "b"),
)
resultado("digitos", ("123 456", 2), normalizar_e_contar("123   456"))
resultado("todos iguais", ("zzz", 1), normalizar_e_contar("zzz"))
resultado(
    "vinte e cinco palavras",
    ("abc " * 24 + "abc", 25),
    normalizar_e_contar("abc   " * 25),
)

pequeno = "ab   " * 400
grande = "ab   " * 4_000
escala("n=2000", 2_000, lambda: normalizar_e_contar(pequeno))
escala("n=20000", 20_000, lambda: normalizar_e_contar(grande))

finalizar()
