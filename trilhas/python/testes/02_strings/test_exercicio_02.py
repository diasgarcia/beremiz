"""Testes do Exercício 02 — O Pergaminho Sem Vogais."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_02.py")
remover_vogais = sol.remover_vogais

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_02.py",
    limite_ccn=5,
    metodos=["remover_vogais"],
    modo="fundamentos",
)

resultado("texto vazio", "", remover_vogais(""))
resultado("uma vogal minuscula", "", remover_vogais("a"))
resultado("uma vogal maiuscula", "", remover_vogais("E"))
resultado("uma consoante", "b", remover_vogais("b"))
resultado("todas as vogais", "", remover_vogais("AEIOUaeiou"))
resultado("Caravana", "Crvn", remover_vogais("Caravana"))
resultado("Ola, mundo!", "l, mnd!", remover_vogais("Ola, mundo!"))
resultado("BANANA", "BNN", remover_vogais("BANANA"))
resultado("y nao e vogal", "Yy", remover_vogais("Yy"))
resultado("apenas digitos", "12345", remover_vogais("12345"))
resultado("Rhythm", "Rhythm", remover_vogais("Rhythm"))
resultado("todos iguais vogais", "", remover_vogais("aaaa"))
resultado("todos iguais consoantes", "bbbb", remover_vogais("bbbb"))
resultado("pontuacao e espacos preservados", "-b_c d!", remover_vogais("a-b_c d!"))
resultado("Escriba 2026", "scrb 2026", remover_vogais("Escriba 2026"))
resultado("caixa misturada", "bcdf", remover_vogais("AbEcIdOfU"))
resultado("vogais no inicio", "XYZ", remover_vogais("aeiouXYZ"))

texto_pequeno = "Ab3! " * 400
texto_grande = "Ab3! " * 4000
escala("n=2000", 2_000, lambda: remover_vogais(texto_pequeno))
escala("n=20000", 20_000, lambda: remover_vogais(texto_grande))

finalizar()
