"""Testes do Exercício 10 — Longest Common Prefix (LeetCode 14)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_10.py")
longest_common_prefix = sol.longest_common_prefix

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_10.py",
    limite_ccn=7,
    metodos=["longest_common_prefix"],
    modo="fundamentos",
)

resultado("exemplo 1 do LeetCode", "fl", longest_common_prefix(["flower", "flow", "flight"]))
resultado("exemplo 2 do LeetCode", "", longest_common_prefix(["dog", "racecar", "car"]))
resultado("lista vazia", "", longest_common_prefix([]))
resultado("uma string vazia", "", longest_common_prefix([""]))
resultado("uma string", "solo", longest_common_prefix(["solo"]))
resultado("segunda mais curta", "a", longest_common_prefix(["ab", "a"]))
resultado("primeira mais curta", "a", longest_common_prefix(["a", "ab", "abc"]))
resultado("todas iguais", "beremiz", longest_common_prefix(["beremiz", "beremiz", "beremiz"]))
resultado("string vazia no fim", "", longest_common_prefix(["abc", "ab", ""]))
resultado("string vazia no inicio", "", longest_common_prefix(["", "ab", "abc"]))
resultado("um caractere igual", "z", longest_common_prefix(["z", "z", "z"]))
resultado("um caractere diferente", "", longest_common_prefix(["a", "b"]))
resultado("divergencia no ultimo caractere", "inte", longest_common_prefix(["inter", "intel", "integro"]))
resultado("caixa sensivel", "", longest_common_prefix(["Abc", "abc"]))
resultado("apenas espacos", "  ", longest_common_prefix(["  ", "   ", "  a"]))

entrada = ["cir", "car"]
resultado("exemplo cir car", "c", longest_common_prefix(entrada))
resultado("entrada preservada", ["cir", "car"], entrada)

pequeno = ["prefixo_comum_" + str(i) for i in range(200)]
grande = ["prefixo_comum_" + str(i) for i in range(2_000)]
escala("n=200", 200, lambda: longest_common_prefix(pequeno))
escala("n=2000", 2_000, lambda: longest_common_prefix(grande))

finalizar()
