"""Testes do Exercício 04 — Reverse String (LeetCode 344)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_04.py")
reverse_string = sol.reverse_string

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_04.py",
    limite_ccn=4,
    metodos=["reverse_string"],
    modo="fundamentos",
)

s = []
reverse_string(s)
resultado("lista vazia", [], s)

s = ["a"]
reverse_string(s)
resultado("um caractere", ["a"], s)

s = ["a", "b"]
reverse_string(s)
resultado("dois caracteres", ["b", "a"], s)

s = ["a", "b", "c"]
reverse_string(s)
resultado("tres caracteres", ["c", "b", "a"], s)

s = ["h", "e", "l", "l", "o"]
reverse_string(s)
resultado("exemplo 1 do LeetCode", ["o", "l", "l", "e", "h"], s)

s = ["H", "a", "n", "n", "a", "h"]
reverse_string(s)
resultado("exemplo 2 do LeetCode", ["h", "a", "n", "n", "a", "H"], s)

s = ["r", "a", "d", "a", "r"]
reverse_string(s)
resultado("palindromo", ["r", "a", "d", "a", "r"], s)

s = ["x", "x", "x", "x"]
reverse_string(s)
resultado("todos iguais", ["x", "x", "x", "x"], s)

s = ["1", "2", "3", "4"]
reverse_string(s)
resultado("quantidade par", ["4", "3", "2", "1"], s)

s = ["1", "2", "3", "4", "5"]
reverse_string(s)
resultado("quantidade impar", ["5", "4", "3", "2", "1"], s)

s = ["A", "b", "C"]
reverse_string(s)
resultado("caixa mista", ["C", "b", "A"], s)

s = ["$", "#", "!"]
reverse_string(s)
resultado("simbolos", ["!", "#", "$"], s)

s = ["a", " ", "b"]
reverse_string(s)
resultado("espaco no meio", ["b", " ", "a"], s)

s = list("abcdefghij" * 10)
reverse_string(s)
resultado("cem caracteres", list("jihgfedcba" * 10), s)

retorno = reverse_string(["a", "b"])
resultado("retorno e None", True, retorno is None)

pequeno = list("abcdefghij" * 200)
grande = list("abcdefghij" * 2000)
escala("n=2000", 2_000, lambda: reverse_string(list(pequeno)))
escala("n=20000", 20_000, lambda: reverse_string(list(grande)))

finalizar()
