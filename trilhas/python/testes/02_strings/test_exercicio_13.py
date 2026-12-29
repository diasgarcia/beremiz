"""Testes do Exercício 13 — Valid Palindrome (LeetCode 125)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_13.py")
is_palindrome = sol.is_palindrome

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_13.py",
    limite_ccn=9,
    metodos=["is_palindrome", "_eh_alfanumerico"],
    modo="fundamentos",
)

resultado("exemplo 1 do LeetCode", True, is_palindrome("A man, a plan, a canal: Panama"))
resultado("exemplo 2 do LeetCode", False, is_palindrome("race a car"))
resultado("exemplo 3 do LeetCode espaco", True, is_palindrome(" "))
resultado("texto vazio", True, is_palindrome(""))
resultado("um caractere", True, is_palindrome("a"))
resultado("apenas pontuacao", True, is_palindrome(".,!?:;"))
resultado("apenas espacos", True, is_palindrome("     "))
resultado("digito e letra 0P", False, is_palindrome("0P"))
resultado("digitos palindromo", True, is_palindrome("12321"))
resultado("digitos nao palindromo", False, is_palindrome("12345"))
resultado("caixa misturada", True, is_palindrome("ArArA"))
resultado("pontuacao assimetrica", True, is_palindrome("...a!b?a..."))
resultado("dois caracteres iguais", True, is_palindrome("aa"))
resultado("dois caracteres diferentes", False, is_palindrome("ab"))
resultado("todos iguais", True, is_palindrome("zzzzzz"))
resultado("palindromo par com simbolos", True, is_palindrome("No 'x' in Nixon"))
resultado("quase palindromo no centro", False, is_palindrome("abca"))
resultado("underline ignorado", True, is_palindrome("_a_b_a_"))

pequeno = "a!b," * 500 + ",b!a" * 500
grande = "a!b," * 5_000 + ",b!a" * 5_000
escala("n=4000", 4_000, lambda: is_palindrome(pequeno))
escala("n=40000", 40_000, lambda: is_palindrome(grande))

finalizar()
