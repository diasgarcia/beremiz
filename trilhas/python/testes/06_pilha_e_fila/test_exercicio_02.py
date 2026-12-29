"""Testes do Exercício 02 — O Histórico de Desfazer."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/06_pilha_e_fila/exercicio_02.py")
aplicar_teclas = sol.aplicar_teclas

iniciar(
    arquivo_fonte="exercicios/06_pilha_e_fila/exercicio_02.py",
    limite_ccn=6,
    metodos=["aplicar_teclas"],
    modo="fundamentos",
)

resultado("entrada vazia", "", aplicar_teclas(""))
resultado("apenas backspaces", "", aplicar_teclas("###"))
resultado("um caractere comum", "a", aplicar_teclas("a"))
resultado("um caractere apagado", "", aplicar_teclas("a#"))
resultado("backspace no meio", "ac", aplicar_teclas("ab#c"))
resultado("apaga tudo no fim", "", aplicar_teclas("ab##"))
resultado("excesso de backspaces antes de digitar", "d", aplicar_teclas("a##c#d"))
resultado("sem nenhum backspace", "beremiz", aplicar_teclas("beremiz"))
resultado("varios ciclos de apagar e redigitar", "xyz", aplicar_teclas("abc###de##xyz"))
resultado("com espacos e digitos", "a 2", aplicar_teclas("a 1#2"))

texto_pequeno = "ab#c" * 500
texto_grande = "ab#c" * 5_000
escala("n=2000", 2_000, lambda: aplicar_teclas(texto_pequeno))
escala("n=20000", 20_000, lambda: aplicar_teclas(texto_grande))

finalizar()
