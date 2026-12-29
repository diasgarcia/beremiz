"""Testes do Exercício 10 — Group Anagrams (LeetCode 49)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_10.py")
group_anagrams = sol.group_anagrams

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_10.py",
    limite_ccn=5,
    metodos=["group_anagrams", "_assinatura_frequencia"],
    modo="fundamentos",
)

resultado("lista vazia", [], group_anagrams([]))
resultado("exemplo 2 do LeetCode string vazia", [[""]], group_anagrams([""]))
resultado("exemplo 3 do LeetCode uma letra", [["a"]], group_anagrams(["a"]))
resultado(
    "exemplo 1 do LeetCode",
    [["eat", "tea", "ate"], ["tan", "nat"], ["bat"]],
    group_anagrams(["eat", "tea", "tan", "ate", "nat", "bat"]),
)
resultado("multiplas strings vazias", [["", "", ""]], group_anagrams(["", "", ""]))
resultado(
    "todas iguais duplicadas",
    [["abc", "abc", "abc"]],
    group_anagrams(["abc", "abc", "abc"]),
)
resultado(
    "sem anagramas entre si",
    [["sol"], ["lua"], ["mar"]],
    group_anagrams(["sol", "lua", "mar"]),
)
resultado(
    "mesmas letras com quantidades diferentes",
    [["aab", "aba"], ["abb", "bab"]],
    group_anagrams(["aab", "abb", "aba", "bab"]),
)
resultado(
    "tamanhos diferentes mesmas letras",
    [["a"], ["aa"], ["aaa"]],
    group_anagrams(["a", "aa", "aaa"]),
)
resultado(
    "duas palavras longas anagramas",
    [["listen", "silent"], ["triangle", "integral"]],
    group_anagrams(["listen", "triangle", "silent", "integral"]),
)

entrada = ["roma", "amor", "ramo"]
resultado("preserva entrada", [["roma", "amor", "ramo"]], group_anagrams(entrada))
resultado("entrada intacta", ["roma", "amor", "ramo"], entrada)

pequeno = ["abcde", "edcba", "fghij", "jihgf"] * 100
grande = ["abcde", "edcba", "fghij", "jihgf"] * 1_000
escala("n=400", 400, lambda: group_anagrams(pequeno))
escala("n=4000", 4_000, lambda: group_anagrams(grande))

finalizar()
