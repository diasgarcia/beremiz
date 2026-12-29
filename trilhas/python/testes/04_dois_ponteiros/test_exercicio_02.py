"""Testes do Exercício 02 — A Caravana Compactada."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/04_dois_ponteiros/exercicio_02.py")
remover_ocorrencias_in_place = sol.remover_ocorrencias_in_place

iniciar(
    arquivo_fonte="exercicios/04_dois_ponteiros/exercicio_02.py",
    limite_ccn=5,
    metodos=["remover_ocorrencias_in_place"],
    modo="fundamentos",
)


def verificar(entrada: list[int], alvo: int) -> tuple[int, list[int]]:
    copia = entrada.copy()
    k = remover_ocorrencias_in_place(copia, alvo)
    return k, copia[:k]


resultado("array vazio", (0, []), verificar([], 3))
resultado("um elemento igual ao alvo", (0, []), verificar([5], 5))
resultado("um elemento diferente do alvo", (1, [7]), verificar([7], 5))
resultado("dois elementos nenhum removido", (2, [1, 2]), verificar([1, 2], 9))
resultado("todos iguais ao alvo", (0, []), verificar([4, 4, 4, 4], 4))
resultado("duplicados no inicio e fim", (2, [2, 2]), verificar([3, 3, 2, 2, 3, 3], 3))
resultado("ordem relativa preservada", (5, [0, 1, 3, 0, 4]), verificar([0, 1, 2, 2, 3, 0, 4], 2))
resultado("todos negativos", (2, [-5, -1]), verificar([-5, -2, -2, -1], -2))
resultado("sem ocorrencia do alvo", (4, [10, 20, 30, 40]), verificar([10, 20, 30, 40], 99))
resultado("alvo alternado", (3, [1, 3, 5]), verificar([1, 0, 3, 0, 5, 0], 0))

mutavel = [3, 2, 2, 3]
id_antes = id(mutavel)
k_mut = remover_ocorrencias_in_place(mutavel, 3)
resultado("mutacao in-place mesma referencia", (True, 2, [2, 2]), (id(mutavel) == id_antes, k_mut, mutavel[:k_mut]))

dados_pequenos = [i % 5 for i in range(2_000)]
dados_grandes = [i % 5 for i in range(20_000)]
escala("n=2000", 2_000, lambda: remover_ocorrencias_in_place(dados_pequenos.copy(), 2))
escala("n=20000", 20_000, lambda: remover_ocorrencias_in_place(dados_grandes.copy(), 2))

finalizar()
