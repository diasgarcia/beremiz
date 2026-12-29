"""Testes do Exercício 05 — Evaluate Reverse Polish Notation (LeetCode 150)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/06_pilha_e_fila/exercicio_05.py")
eval_rpn = sol.eval_rpn

iniciar(
    arquivo_fonte="exercicios/06_pilha_e_fila/exercicio_05.py",
    limite_ccn=7,
    metodos=["eval_rpn"],
    modo="fundamentos",
)

resultado("entrada vazia", 0, eval_rpn([]))
resultado("unico numero positivo", 42, eval_rpn(["42"]))
resultado("unico numero negativo", -15, eval_rpn(["-15"]))
resultado("exemplo 1 do LeetCode", 9, eval_rpn(["2", "1", "+", "3", "*"]))
resultado("exemplo 2 do LeetCode", 6, eval_rpn(["4", "13", "5", "/", "+"]))
resultado(
    "exemplo 3 do LeetCode",
    22,
    eval_rpn(["10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"]),
)
resultado("ordem da subtracao", -9, eval_rpn(["4", "13", "-"]))
resultado("divisao negativa trunca para zero", -3, eval_rpn(["-7", "2", "/"]))
resultado("divisao positiva por negativo trunca para zero", -3, eval_rpn(["7", "-2", "/"]))
resultado("divisao de dois negativos", 3, eval_rpn(["-7", "-2", "/"]))
resultado("zero dividido por negativo", 0, eval_rpn(["0", "-5", "/"]))

original = ["10", "3", "-"]
resultado("entrada preservada", 7, eval_rpn(original))
resultado("lista original intacta", ["10", "3", "-"], original)

tokens_pequenos = ["1"] + [t for _ in range(1_000) for t in ("1", "+")]
tokens_grandes = ["1"] + [t for _ in range(10_000) for t in ("1", "+")]
escala("n=2001", 2_001, lambda: eval_rpn(tokens_pequenos))
escala("n=20001", 20_001, lambda: eval_rpn(tokens_grandes))

finalizar()
