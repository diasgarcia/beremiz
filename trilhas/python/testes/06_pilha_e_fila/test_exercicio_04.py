"""Testes do Exercício 04 — O Balanceador de Portas."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/06_pilha_e_fila/exercicio_04.py")
minimo_para_balancear = sol.minimo_para_balancear

iniciar(
    arquivo_fonte="exercicios/06_pilha_e_fila/exercicio_04.py",
    limite_ccn=6,
    metodos=["minimo_para_balancear"],
    modo="fundamentos",
)

resultado("entrada vazia", 0, minimo_para_balancear(""))
resultado("ja balanceada simples", 0, minimo_para_balancear("()"))
resultado("ja balanceada aninhada", 0, minimo_para_balancear("((()()))"))
resultado("um fechamento sem abertura", 1, minimo_para_balancear(")"))
resultado("uma abertura nao fechada", 1, minimo_para_balancear("("))
resultado("fechamento excedente", 1, minimo_para_balancear("())"))
resultado("tres aberturas sem fechar", 3, minimo_para_balancear("((("))
resultado("tres fechamentos sem abrir", 3, minimo_para_balancear(")))"))
resultado("ordem invertida", 2, minimo_para_balancear(")("))
resultado("misto com sobras dos dois lados", 4, minimo_para_balancear("()))(("))
resultado("alternancia desbalanceada", 2, minimo_para_balancear(")()()("))

s_pequena = ")(" * 1_000
s_grande = ")(" * 10_000
escala("n=2000", 2_000, lambda: minimo_para_balancear(s_pequena))
escala("n=20000", 20_000, lambda: minimo_para_balancear(s_grande))

finalizar()
