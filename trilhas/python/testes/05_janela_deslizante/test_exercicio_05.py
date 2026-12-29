"""Testes do Exercício 05 — O Mercado de Frutas Únicas."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/05_janela_deslizante/exercicio_05.py")
maior_subarray_elementos_distintos = sol.maior_subarray_elementos_distintos

iniciar(
    arquivo_fonte="exercicios/05_janela_deslizante/exercicio_05.py",
    limite_ccn=6,
    metodos=["maior_subarray_elementos_distintos"],
    modo="fundamentos",
)

resultado("entrada vazia", 0, maior_subarray_elementos_distintos([]))
resultado("um elemento", 1, maior_subarray_elementos_distintos([5]))
resultado("todos iguais", 1, maior_subarray_elementos_distintos([7, 7, 7, 7, 7]))
resultado("todos unicos", 5, maior_subarray_elementos_distintos([10, 20, 30, 40, 50]))
resultado("repeticao obriga encolher varios", 5, maior_subarray_elementos_distintos([1, 2, 1, 3, 4, 2, 5]))
resultado("resposta no inicio", 4, maior_subarray_elementos_distintos([1, 2, 3, 4, 4, 4]))
resultado("resposta encostada no final", 5, maior_subarray_elementos_distintos([9, 9, 1, 2, 3, 4]))
resultado("palindromo com repeticao nas pontas", 3, maior_subarray_elementos_distintos([1, 2, 3, 2, 1]))
resultado("negativos e zeros", 4, maior_subarray_elementos_distintos([-2, 0, -2, 1, 3, 0]))
resultado("alternancia de dois valores", 2, maior_subarray_elementos_distintos([1, 2, 1, 2, 1, 2]))

original = [1, 2, 1, 3, 4, 2, 5]
resultado("entrada preservada retorno", 5, maior_subarray_elementos_distintos(original))
resultado("entrada inalterada", [1, 2, 1, 3, 4, 2, 5], original)

dados_pequenos = [(i * 13) % 50 for i in range(2_000)]
dados_grandes = [(i * 13) % 50 for i in range(20_000)]
escala("n=2000", 2_000, lambda: maior_subarray_elementos_distintos(dados_pequenos))
escala("n=20000", 20_000, lambda: maior_subarray_elementos_distintos(dados_grandes))

finalizar()
