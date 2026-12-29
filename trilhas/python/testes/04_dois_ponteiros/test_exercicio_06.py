"""Testes do Exercício 06 — O Encontro de Duas Caravanas."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/04_dois_ponteiros/exercicio_06.py")
mesclar_ordenadas = sol.mesclar_ordenadas

iniciar(
    arquivo_fonte="exercicios/04_dois_ponteiros/exercicio_06.py",
    limite_ccn=8,
    metodos=["mesclar_ordenadas"],
    modo="fundamentos",
)

resultado("ambas vazias", [], mesclar_ordenadas([], []))
resultado("primeira vazia", [1, 2, 3], mesclar_ordenadas([], [1, 2, 3]))
resultado("segunda vazia", [4, 5], mesclar_ordenadas([4, 5], []))
resultado("um elemento cada", [1, 2], mesclar_ordenadas([2], [1]))
resultado("intercaladas perfeitas", [1, 2, 3, 4, 5, 6], mesclar_ordenadas([1, 3, 5], [2, 4, 6]))
resultado("todos iguais", [7, 7, 7, 7, 7], mesclar_ordenadas([7, 7], [7, 7, 7]))
resultado("negativos e positivos", [-10, -5, -3, 0, 2, 4], mesclar_ordenadas([-5, 0, 4], [-10, -3, 2]))
resultado("duplicados no inicio e fim", [1, 1, 1, 5, 9, 9, 9], mesclar_ordenadas([1, 1, 9], [1, 5, 9, 9]))
resultado("primeira toda menor que segunda", [1, 2, 3, 10, 20], mesclar_ordenadas([1, 2, 3], [10, 20]))
resultado("segunda toda menor que primeira", [-9, -8, 1, 2], mesclar_ordenadas([1, 2], [-9, -8]))

a_orig = [1, 4, 7]
b_orig = [2, 4, 9]
resultado("mescla preservando entradas", [1, 2, 4, 4, 7, 9], mesclar_ordenadas(a_orig, b_orig))
resultado("entrada a inalterada", [1, 4, 7], a_orig)
resultado("entrada b inalterada", [2, 4, 9], b_orig)

a_peq = list(range(0, 2_000, 2))
b_peq = list(range(1, 2_000, 2))
a_grd = list(range(0, 20_000, 2))
b_grd = list(range(1, 20_000, 2))
escala("n=2000", 2_000, lambda: mesclar_ordenadas(a_peq, b_peq))
escala("n=20000", 20_000, lambda: mesclar_ordenadas(a_grd, b_grd))

finalizar()
