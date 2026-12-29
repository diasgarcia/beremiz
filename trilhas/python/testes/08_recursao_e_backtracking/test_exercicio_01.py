"""Testes do Exercício 01 — Soma Recursiva de Dígitos."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/08_recursao_e_backtracking/exercicio_01.py")
soma_digitos_recursiva = sol.soma_digitos_recursiva

iniciar(
    arquivo_fonte="exercicios/08_recursao_e_backtracking/exercicio_01.py",
    limite_ccn=4,
    metodos=["soma_digitos_recursiva"],
    modo="fundamentos",
)

resultado("caso base zero", 0, soma_digitos_recursiva(0))
resultado("unico digito 1", 1, soma_digitos_recursiva(1))
resultado("unico digito 9", 9, soma_digitos_recursiva(9))
resultado("dois digitos 10", 1, soma_digitos_recursiva(10))
resultado("dois digitos 42", 6, soma_digitos_recursiva(42))
resultado("zeros internos 1005", 6, soma_digitos_recursiva(1005))
resultado("digitos repetidos 7777", 28, soma_digitos_recursiva(7777))
resultado("sequencia 123456789", 45, soma_digitos_recursiva(123456789))
resultado("potencia de dez 1000000", 1, soma_digitos_recursiva(1_000_000))
resultado("todos noves 999999", 54, soma_digitos_recursiva(999_999))
resultado("numero grande 10^18 - 1", 162, soma_digitos_recursiva(10**18 - 1))

pequeno = 10**20 - 1
grande = 10**200 - 1
escala("d=20", 20, lambda: soma_digitos_recursiva(pequeno))
escala("d=200", 200, lambda: soma_digitos_recursiva(grande))

finalizar()
