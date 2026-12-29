"""Testes do Exercício 04 — A Fronteira dos Iguais."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/07_busca_binaria/exercicio_04.py")
contar_ocorrencias = sol.contar_ocorrencias

iniciar(
    arquivo_fonte="exercicios/07_busca_binaria/exercicio_04.py",
    limite_ccn=6,
    metodos=["contar_ocorrencias"],
    modo="fundamentos",
)

resultado("array vazio", 0, contar_ocorrencias([], 3))
resultado("unico elemento encontrado", 1, contar_ocorrencias([3], 3))
resultado("unico elemento ausente", 0, contar_ocorrencias([3], 2))
resultado("dois elementos iguais", 2, contar_ocorrencias([7, 7], 7))
resultado("dois elementos distintos", 1, contar_ocorrencias([7, 9], 9))
resultado("bloco no meio", 3, contar_ocorrencias([1, 2, 2, 2, 3, 5], 2))
resultado("todos elementos iguais ao alvo", 4, contar_ocorrencias([4, 4, 4, 4], 4))
resultado("bloco no inicio", 3, contar_ocorrencias([1, 1, 1, 5, 6], 1))
resultado("bloco no fim", 2, contar_ocorrencias([1, 2, 8, 8], 8))
resultado("alvo menor que todos", 0, contar_ocorrencias([5, 5, 6, 7], 1))
resultado("alvo maior que todos", 0, contar_ocorrencias([5, 5, 6, 7], 9))
resultado("alvo ausente no meio", 0, contar_ocorrencias([1, 2, 5, 6], 3))

original = [1, 2, 2, 2, 3]
resultado("entrada preservada", 3, contar_ocorrencias(original, 2))
resultado("lista original intacta", [1, 2, 2, 2, 3], original)

arr_pequeno = [i // 10 for i in range(2_000)]
arr_grande = [i // 10 for i in range(20_000)]
escala("n=2000", 2_000, lambda: contar_ocorrencias(arr_pequeno, 100))
escala("n=20000", 20_000, lambda: contar_ocorrencias(arr_grande, 1_000))

finalizar()
