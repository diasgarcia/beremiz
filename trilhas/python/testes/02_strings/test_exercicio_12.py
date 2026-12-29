"""Testes do Exercício 12 — O Manuscrito Restaurado."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_12.py")
limpar_e_filtrar = sol.limpar_e_filtrar

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_12.py",
    limite_ccn=9,
    metodos=["limpar_e_filtrar"],
    modo="fundamentos",
)

resultado("texto vazio", ("", ""), limpar_e_filtrar(""))
resultado("apenas espacos", ("", ""), limpar_e_filtrar("     "))
resultado("um espaco", ("", ""), limpar_e_filtrar(" "))
resultado("um caractere", ("a", "a"), limpar_e_filtrar("a"))
resultado("uma letra maiuscula com espacos", ("Z", "z"), limpar_e_filtrar("  Z  "))
resultado("espacos nas duas bordas", ("Ola, Mundo!", "olamundo"), limpar_e_filtrar("  Ola, Mundo!  "))
resultado("espacos so na esquerda", ("abc", "abc"), limpar_e_filtrar("   abc"))
resultado("espacos so na direita", ("abc", "abc"), limpar_e_filtrar("abc   "))
resultado("espacos internos preservados no trim", ("a   b", "ab"), limpar_e_filtrar("  a   b  "))
resultado("apenas pontuacao", ("...", ""), limpar_e_filtrar("  ...  "))
resultado("letras e digitos misturados", ("A-1, B-2!", "a1b2"), limpar_e_filtrar("A-1, B-2!"))
resultado("todos iguais", ("aaaa", "aaaa"), limpar_e_filtrar("aaaa"))
resultado("digitos puros", ("0123456789", "0123456789"), limpar_e_filtrar(" 0123456789 "))
resultado("frase palindroma classica", ("A man, a plan, a canal: Panama", "amanaplanacanalpanama"), limpar_e_filtrar("  A man, a plan, a canal: Panama  "))
resultado("sem espacos nas bordas", ("Beremiz_2026!", "beremiz2026"), limpar_e_filtrar("Beremiz_2026!"))

pequeno = "  Abc-123! " * 200
grande = "  Abc-123! " * 2_000
escala("n=2200", 2_200, lambda: limpar_e_filtrar(pequeno))
escala("n=22000", 22_000, lambda: limpar_e_filtrar(grande))

finalizar()
