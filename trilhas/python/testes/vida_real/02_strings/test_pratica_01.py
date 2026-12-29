"""Testes da Prática 01 — Gerador de Slug de URL."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/02_strings/pratica_01.py")
gerar_slug = sol.gerar_slug

iniciar(
    arquivo_fonte="vida_real/02_strings/pratica_01.py",
    limite_ccn=4,
    metodos=["gerar_slug"],
    modo="vida_real",
)

resultado("texto vazio", "", gerar_slug(""))
resultado("apenas espacos", "", gerar_slug("     "))
resultado("apenas simbolos e hifens", "", gerar_slug("  !!! --- @@@  "))
resultado("um caractere", "a", gerar_slug("A"))
resultado("um digito", "7", gerar_slug("7"))
resultado(
    "titulo com acentos e digito",
    "introducao-a-programacao-em-python-3",
    gerar_slug("Introdução à Programação em Python 3!"),
)
resultado(
    "espacos multiplos e hifens nas bordas",
    "ola-mundo-2026",
    gerar_slug("  Olá,   Mundo---2026!  "),
)
resultado(
    "acentos diversos e pontuacao",
    "cafe-pao-edicao-1",
    gerar_slug("Café & Pão (edição #1)"),
)
resultado(
    "simbolos tecnicos e underline",
    "c-vs-python-3-12",
    gerar_slug("C++ vs Python_3.12"),
)
resultado(
    "ja em formato slug",
    "algoritmos-e-estruturas",
    gerar_slug("algoritmos-e-estruturas"),
)
resultado(
    "caixa toda maiuscula com cedilha",
    "ACAO-ESTRATEGICA".lower(),
    gerar_slug("AÇÃO ESTRATÉGICA"),
)
resultado(
    "apenas acento solto e espaco",
    "e",
    gerar_slug("  É  "),
)
resultado(
    "quebra de linha e tabulacao",
    "titulo-com-quebra",
    gerar_slug("Título\tcom\nquebra"),
)

pequeno = "Introdução à Engenharia de Dados! " * 100
grande = "Introdução à Engenharia de Dados! " * 1_000
escala("n=3400", 3_400, lambda: gerar_slug(pequeno))
escala("n=34000", 34_000, lambda: gerar_slug(grande))

finalizar()
