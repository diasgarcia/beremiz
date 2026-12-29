"""Testes do Exercício 09 — Caçador de Anagramas na Janela."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/05_janela_deslizante/exercicio_09.py")
encontrar_indices_anagramas = sol.encontrar_indices_anagramas

iniciar(
    arquivo_fonte="exercicios/05_janela_deslizante/exercicio_09.py",
    limite_ccn=9,
    metodos=["encontrar_indices_anagramas", "_atualizar_caractere"],
    modo="fundamentos",
)

resultado("texto vazio", [], encontrar_indices_anagramas("", "abc"))
resultado("padrao vazio", [], encontrar_indices_anagramas("abc", ""))
resultado("padrao maior que texto", [], encontrar_indices_anagramas("ab", "abc"))
resultado("padrao tamanho 1", [0, 2, 4], encontrar_indices_anagramas("abaca", "a"))
resultado("padrao tamanho igual ao texto valido", [0], encontrar_indices_anagramas("bca", "abc"))
resultado("padrao tamanho igual ao texto invalido", [], encontrar_indices_anagramas("bcd", "abc"))
resultado("exemplo classico cbaebabacd", [0, 6], encontrar_indices_anagramas("cbaebabacd", "abc"))
resultado("anagramas sobrepostos", [0, 1, 2], encontrar_indices_anagramas("abab", "ab"))
resultado("todos caracteres iguais", [0, 1, 2], encontrar_indices_anagramas("aaaa", "aa"))
resultado("nenhuma janela valida", [], encontrar_indices_anagramas("abcdefg", "xyz"))
resultado("resposta encostada no final", [4], encontrar_indices_anagramas("xxxxcab", "abc"))
resultado("padrao com letras repetidas", [0, 1, 2, 4], encontrar_indices_anagramas("baababa", "aab"))

texto_pequeno = "cbaebabacd" * 200
texto_grande = "cbaebabacd" * 2_000
escala("n=2000", 2_000, lambda: encontrar_indices_anagramas(texto_pequeno, "abc"))
escala("n=20000", 20_000, lambda: encontrar_indices_anagramas(texto_grande, "abc"))

finalizar()
