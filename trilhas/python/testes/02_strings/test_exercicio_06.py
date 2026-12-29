"""Testes do Exercício 06 — Find the Index of the First Occurrence in a String (LeetCode 28)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_06.py")
str_str = sol.str_str

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_06.py",
    limite_ccn=5,
    metodos=["str_str"],
    modo="fundamentos",
)

resultado("exemplo 1 do LeetCode", 0, str_str("sadbutsad", "sad"))
resultado("exemplo 2 do LeetCode", -1, str_str("leetcode", "leeto"))
resultado("sadbutsad but", 3, str_str("sadbutsad", "but"))
resultado("hello ll", 2, str_str("hello", "ll"))
resultado("hello lo", 3, str_str("hello", "lo"))
resultado("mississippi issip", 4, str_str("mississippi", "issip"))
resultado("mississippi issi", 1, str_str("mississippi", "issi"))
resultado("sem ocorrencia aaaaa bba", -1, str_str("aaaaa", "bba"))
resultado("agulha maior que palheiro", -1, str_str("abc", "abcd"))
resultado("um caractere no inicio", 0, str_str("abc", "a"))
resultado("um caractere no fim", 2, str_str("abc", "c"))
resultado("um caractere ausente", -1, str_str("abc", "z"))
resultado("iguais", 0, str_str("abc", "abc"))
resultado("sobreposicao aba em abababa", 0, str_str("abababa", "aba"))
resultado("banana na", 2, str_str("banana", "na"))
resultado("todos iguais zzz em zzzzzzzzzz", 0, str_str("zzzzzzzzzz", "zzz"))
resultado("sufixo gh em abcdefgh", 6, str_str("abcdefgh", "gh"))
resultado("cem caracteres", 2, str_str("abc" * 33 + "z", "cab"))
resultado(
    "ocorrencia no fim de texto longo", 100, str_str("x" * 100 + "abc", "abc")
)
resultado("aab no fim", 998, str_str("a" * 1000 + "b", "aab"))

pequeno = "ab" * 1_000
grande = "ab" * 10_000
escala("n=2000", 2_000, lambda: str_str(pequeno, "zz"))
escala("n=20000", 20_000, lambda: str_str(grande, "zz"))

finalizar()
