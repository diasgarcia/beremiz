"""Testes do Exercício 01 — O Censo do Escriba."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_01.py")
classificar_texto = sol.classificar_texto

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_01.py",
    limite_ccn=7,
    metodos=["classificar_texto"],
    modo="fundamentos",
)

resultado("texto vazio", (0, 0, 0, 0), classificar_texto(""))
resultado("uma vogal minuscula", (1, 0, 0, 0), classificar_texto("a"))
resultado("uma consoante maiuscula", (0, 1, 0, 0), classificar_texto("B"))
resultado("um digito", (0, 0, 1, 0), classificar_texto("7"))
resultado("um simbolo", (0, 0, 0, 1), classificar_texto("?"))
resultado("apenas espacos", (0, 0, 0, 3), classificar_texto("   "))
resultado("Caravana", (4, 4, 0, 0), classificar_texto("Caravana"))
resultado("todas as vogais", (10, 0, 0, 0), classificar_texto("AEIOUaeiou"))
resultado("apenas digitos", (0, 0, 5, 0), classificar_texto("12345"))
resultado("letras misturadas", (2, 4, 0, 0), classificar_texto("AbCdEf"))
resultado("y e consoante", (0, 2, 0, 0), classificar_texto("Yy"))
resultado("pontuacao e espacos", (0, 0, 0, 7), classificar_texto("!@ #..."))
resultado("exemplo misto", (4, 4, 2, 5), classificar_texto("Ola, mundo! 42?"))
resultado("todos iguais", (0, 4, 0, 0), classificar_texto("bbbb"))
resultado("cem consoantes", (0, 100, 0, 0), classificar_texto("z" * 100))
resultado("misto grande", (1, 5, 3, 2), classificar_texto("abc123XYZ!!"))

texto_pequeno = "Ab3! " * 400
texto_grande = "Ab3! " * 4000
escala("n=2000", 2_000, lambda: classificar_texto(texto_pequeno))
escala("n=20000", 20_000, lambda: classificar_texto(texto_grande))

finalizar()
