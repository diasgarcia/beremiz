"""Testes do Exercício 03 — Move Zeroes (LeetCode 283)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/04_dois_ponteiros/exercicio_03.py")
move_zeroes = sol.move_zeroes

iniciar(
    arquivo_fonte="exercicios/04_dois_ponteiros/exercicio_03.py",
    limite_ccn=5,
    metodos=["move_zeroes"],
    modo="fundamentos",
)


def executar(entrada: list[int]) -> tuple[None, list[int]]:
    copia = entrada.copy()
    retorno = move_zeroes(copia)
    return retorno, copia


resultado("array vazio", (None, []), executar([]))
resultado("um elemento zero", (None, [0]), executar([0]))
resultado("um elemento nao zero", (None, [7]), executar([7]))
resultado("dois elementos zero na frente", (None, [5, 0]), executar([0, 5]))
resultado("dois elementos zero no fim", (None, [5, 0]), executar([5, 0]))
resultado("exemplo 1 do LeetCode", (None, [1, 3, 12, 0, 0]), executar([0, 1, 0, 3, 12]))
resultado("todos zeros", (None, [0, 0, 0, 0]), executar([0, 0, 0, 0]))
resultado("sem zeros", (None, [1, 2, 3, 4]), executar([1, 2, 3, 4]))
resultado("negativos com zeros", (None, [-3, -1, -7, 0, 0]), executar([0, -3, 0, -1, -7]))
resultado("zeros consecutivos no inicio e fim", (None, [2, 9, 0, 0, 0, 0]), executar([0, 0, 2, 9, 0, 0]))
resultado("nao zeros repetidos", (None, [4, 4, 1, 4, 0, 0]), executar([4, 0, 4, 1, 0, 4]))

mutavel = [0, 1, 0, 3, 12]
id_antes = id(mutavel)
move_zeroes(mutavel)
resultado("in-place na mesma instancia", (True, [1, 3, 12, 0, 0]), (id(mutavel) == id_antes, mutavel))

dados_pequenos = [0 if i % 3 == 0 else i for i in range(2_000)]
dados_grandes = [0 if i % 3 == 0 else i for i in range(20_000)]
escala("n=2000", 2_000, lambda: move_zeroes(dados_pequenos.copy()))
escala("n=20000", 20_000, lambda: move_zeroes(dados_grandes.copy()))

finalizar()
