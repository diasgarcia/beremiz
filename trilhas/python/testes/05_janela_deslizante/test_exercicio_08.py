"""Testes do Exercício 08 — Longest Repeating Character Replacement (LeetCode 424)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/05_janela_deslizante/exercicio_08.py")
character_replacement = sol.character_replacement

iniciar(
    arquivo_fonte="exercicios/05_janela_deslizante/exercicio_08.py",
    limite_ccn=7,
    metodos=["character_replacement"],
    modo="fundamentos",
)

resultado("entrada vazia", 0, character_replacement("", 2))
resultado("um caractere k zero", 1, character_replacement("A", 0))
resultado("exemplo 1 do LeetCode", 4, character_replacement("ABAB", 2))
resultado("exemplo 2 do LeetCode", 4, character_replacement("AABABBA", 1))
resultado("todos caracteres iguais k zero", 5, character_replacement("AAAAA", 0))
resultado("todos caracteres unicos k zero", 1, character_replacement("ABCDEF", 0))
resultado("todos caracteres unicos k igual a 2", 3, character_replacement("ABCDEF", 2))
resultado("k maior que tamanho", 5, character_replacement("ABCDE", 10))
resultado("k igual a tamanho", 4, character_replacement("WXYZ", 4))
resultado("resposta encostada no final", 6, character_replacement("XYZAAABAA", 1))
resultado("resposta no inicio", 4, character_replacement("BBABXYZ", 1))
resultado("alternancia longa com k 2", 5, character_replacement("ABABAB", 2))

texto_pequeno = "AABABBA" * 300
texto_grande = "AABABBA" * 3_000
escala("n=2100", 2_100, lambda: character_replacement(texto_pequeno, 3))
escala("n=21000", 21_000, lambda: character_replacement(texto_grande, 3))

finalizar()
