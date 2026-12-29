"""Testes do Exercício 03 — Exponenciação Rápida por Divisão e Conquista."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/08_recursao_e_backtracking/exercicio_03.py")
potencia_rapida = sol.potencia_rapida

iniciar(
    arquivo_fonte="exercicios/08_recursao_e_backtracking/exercicio_03.py",
    limite_ccn=5,
    metodos=["potencia_rapida"],
    modo="fundamentos",
)

resultado("expoente zero", 1, potencia_rapida(2, 0))
resultado("zero elevado a zero", 1, potencia_rapida(0, 0))
resultado("zero elevado a positivo", 0, potencia_rapida(0, 7))
resultado("expoente um", 5, potencia_rapida(5, 1))
resultado("base um expoente alto", 1, potencia_rapida(1, 1000))
resultado("base menos um par", 1, potencia_rapida(-1, 42))
resultado("base menos um impar", -1, potencia_rapida(-1, 43))
resultado("dois a decima", 1024, potencia_rapida(2, 10))
resultado("tres a quinta", 243, potencia_rapida(3, 5))
resultado("negativo impar", -8, potencia_rapida(-2, 3))
resultado("negativo par", 16, potencia_rapida(-2, 4))
resultado("potencia grande 2^60", 1 << 60, potencia_rapida(2, 60))

escala("expoente=100", 100, lambda: potencia_rapida(1, 100))
escala("expoente=100000", 100_000, lambda: potencia_rapida(1, 100_000))

finalizar()
