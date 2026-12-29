"""Testes do Exercício 08 — O Pergaminho Compactado."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_08.py")
codificar_corridas = sol.codificar_corridas

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_08.py",
    limite_ccn=7,
    metodos=["codificar_corridas"],
    modo="fundamentos",
)

resultado("texto vazio", "", codificar_corridas(""))
resultado("um caractere", "a1", codificar_corridas("a"))
resultado("dois iguais", "a2", codificar_corridas("aa"))
resultado("tres iguais", "a3", codificar_corridas("aaa"))
resultado("aaabbc", "a3b2c1", codificar_corridas("aaabbc"))
resultado("abc", "a1b1c1", codificar_corridas("abc"))
resultado("aabbaa", "a2b2a2", codificar_corridas("aabbaa"))
resultado("caixa sensivel Aa", "A1a1", codificar_corridas("Aa"))
resultado("aaaAAA", "a3A3", codificar_corridas("aaaAAA"))
resultado("b dez vezes", "a1b10c1", codificar_corridas("a" + "b" * 10 + "c"))
resultado("dez a", "a10", codificar_corridas("a" * 10))
resultado("onze a", "a11", codificar_corridas("a" * 11))
resultado("abcd", "a1b1c1d1", codificar_corridas("abcd"))
resultado("zzzz", "z4", codificar_corridas("zzzz"))
resultado("aabbccdd", "a2b2c2d2", codificar_corridas("aabbccdd"))
resultado("ab", "a1b1", codificar_corridas("ab"))
resultado("a  b", "a1 2b1", codificar_corridas("a  b"))
resultado("x3 y2 x4", "x3y2x4", codificar_corridas("xxx" + "yy" + "xxxx"))
resultado("cem a", "a100", codificar_corridas("a" * 100))
resultado("ab repetido cinquenta", "a1b1" * 50, codificar_corridas("ab" * 50))

pequeno = "aaab" * 500
grande = "aaab" * 5_000
escala("n=2000", 2_000, lambda: codificar_corridas(pequeno))
escala("n=20000", 20_000, lambda: codificar_corridas(grande))

finalizar()
