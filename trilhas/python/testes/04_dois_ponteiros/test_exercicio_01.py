"""Testes do Exercício 01 — O Espelho da Estrada."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/04_dois_ponteiros/exercicio_01.py")
eh_lista_espelhada = sol.eh_lista_espelhada

iniciar(
    arquivo_fonte="exercicios/04_dois_ponteiros/exercicio_01.py",
    limite_ccn=5,
    metodos=["eh_lista_espelhada"],
    modo="fundamentos",
)

resultado("array vazio", True, eh_lista_espelhada([]))
resultado("um elemento", True, eh_lista_espelhada([7]))
resultado("dois elementos iguais", True, eh_lista_espelhada([4, 4]))
resultado("dois elementos diferentes", False, eh_lista_espelhada([4, 5]))
resultado("todos iguais tamanho impar", True, eh_lista_espelhada([3, 3, 3, 3, 3]))
resultado("todos iguais tamanho par", True, eh_lista_espelhada([8, 8, 8, 8]))
resultado("palindromo impar", True, eh_lista_espelhada([1, 2, 3, 2, 1]))
resultado("palindromo par", True, eh_lista_espelhada([1, 2, 2, 1]))
resultado("todos negativos espelhados", True, eh_lista_espelhada([-5, -2, -2, -5]))
resultado("duplicados nas pontas mas falha no meio", False, eh_lista_espelhada([9, 9, 1, 2, 9, 9]))
resultado("falha logo nas pontas", False, eh_lista_espelhada([1, 2, 3, 2, 9]))
resultado("valores extremos", True, eh_lista_espelhada([-(10**9), 0, 10**9, 0, -(10**9)]))

original = [10, 20, 30, 20, 10]
resultado("preserva lista entrada", True, eh_lista_espelhada(original))
resultado("entrada inalterada", [10, 20, 30, 20, 10], original)

metade_p = list(range(1_000))
dados_pequenos = metade_p + metade_p[::-1]
metade_g = list(range(10_000))
dados_grandes = metade_g + metade_g[::-1]
escala("n=2000", 2_000, lambda: eh_lista_espelhada(dados_pequenos))
escala("n=20000", 20_000, lambda: eh_lista_espelhada(dados_grandes))

finalizar()
