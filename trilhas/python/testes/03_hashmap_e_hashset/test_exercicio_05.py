"""Testes do Exercício 05 — Valid Anagram (LeetCode 242)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_05.py")
is_anagram = sol.is_anagram

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_05.py",
    limite_ccn=6,
    metodos=["is_anagram"],
    modo="fundamentos",
)

resultado("exemplo 1 do LeetCode", True, is_anagram("anagram", "nagaram"))
resultado("exemplo 2 do LeetCode", False, is_anagram("rat", "car"))
resultado("ambas vazias", True, is_anagram("", ""))
resultado("uma vazia", False, is_anagram("", "a"))
resultado("unico igual", True, is_anagram("x", "x"))
resultado("unico diferente", False, is_anagram("x", "y"))
resultado("tamanhos diferentes", False, is_anagram("ab", "abc"))
resultado("mesmas letras frequencias diferentes", False, is_anagram("aabb", "aaab"))
resultado("todos iguais", True, is_anagram("zzzz", "zzzz"))
resultado("caixa sensivel", False, is_anagram("Abc", "abc"))
resultado("unicode com acentos", True, is_anagram("café", "éfac"))
resultado("unicode falso", False, is_anagram("café", "cafe"))
resultado("espacos e pontuacao", True, is_anagram("a b!", "!b a"))
resultado("palindromo anagrama", True, is_anagram("listen", "silent"))

peq_s = "abcde" * 400
peq_t = "edcba" * 400
grd_s = "abcde" * 4_000
grd_t = "edcba" * 4_000
escala("n=2000", 2_000, lambda: is_anagram(peq_s, peq_t))
escala("n=20000", 20_000, lambda: is_anagram(grd_s, grd_t))

finalizar()
