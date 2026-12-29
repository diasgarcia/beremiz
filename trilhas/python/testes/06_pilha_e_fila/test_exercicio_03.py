"""Testes do Exercício 03 — Valid Parentheses (LeetCode 20)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/06_pilha_e_fila/exercicio_03.py")
is_valid = sol.is_valid

iniciar(
    arquivo_fonte="exercicios/06_pilha_e_fila/exercicio_03.py",
    limite_ccn=7,
    metodos=["is_valid"],
    modo="fundamentos",
)

resultado("entrada vazia", True, is_valid(""))
resultado("par simples", True, is_valid("()"))
resultado("tres tipos sequenciais", True, is_valid("()[]{}"))
resultado("aninhamento valido", True, is_valid("{[()]}"))
resultado("fechamento sem abertura", False, is_valid(")"))
resultado("abertura nao fechada", False, is_valid("((("))
resultado("tipos trocados", False, is_valid("(]"))
resultado("ordem cruzada invalida", False, is_valid("([)]"))
resultado("fechamento extra no fim", False, is_valid("()[]]"))
resultado("abertura extra no inicio", False, is_valid("[()"))
resultado("aninhamento profundo valido", True, is_valid("((([[{{}}]])))"))
resultado("blocos combinados validos", True, is_valid("{[]}(()[{}])"))

entrada_pequena = "([{" * 400 + "}])" * 400
entrada_grande = "([{" * 4_000 + "}])" * 4_000
escala("n=2400", 2_400, lambda: is_valid(entrada_pequena))
escala("n=24000", 24_000, lambda: is_valid(entrada_grande))

finalizar()
