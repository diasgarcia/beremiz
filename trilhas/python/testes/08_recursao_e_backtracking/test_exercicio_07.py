"""Testes do Exercício 07 — Combinações de Tamanho k com Poda."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/08_recursao_e_backtracking/exercicio_07.py")
combinacoes_de_tamanho_k = sol.combinacoes_de_tamanho_k

iniciar(
    arquivo_fonte="exercicios/08_recursao_e_backtracking/exercicio_07.py",
    limite_ccn=6,
    metodos=["combinacoes_de_tamanho_k"],
    modo="fundamentos",
)

resultado("n=0 k=0", [[]], combinacoes_de_tamanho_k(0, 0))
resultado("n=3 k=0", [[]], combinacoes_de_tamanho_k(3, 0))
resultado("k maior que n", [], combinacoes_de_tamanho_k(2, 3))
resultado("n=0 k=1", [], combinacoes_de_tamanho_k(0, 1))
resultado("unico elemento n=1 k=1", [[1]], combinacoes_de_tamanho_k(1, 1))
resultado("k igual a n", [[1, 2, 3]], combinacoes_de_tamanho_k(3, 3))
resultado("k=1 gera unitarios", [[1], [2], [3], [4]], combinacoes_de_tamanho_k(4, 1))
resultado(
    "n=4 k=2",
    [[1, 2], [1, 3], [1, 4], [2, 3], [2, 4], [3, 4]],
    sorted(combinacoes_de_tamanho_k(4, 2)),
)
resultado(
    "n=4 k=3",
    [[1, 2, 3], [1, 2, 4], [1, 3, 4], [2, 3, 4]],
    sorted(combinacoes_de_tamanho_k(4, 3)),
)

saida = combinacoes_de_tamanho_k(6, 3)
resultado("quantidade C(6,3)=20", 20, len(saida))
resultado("listas independentes copia na folha", 20, len({id(c) for c in saida}))

escala("n=10 k=4", 210, lambda: combinacoes_de_tamanho_k(10, 4))
escala("n=14 k=4", 1001, lambda: combinacoes_de_tamanho_k(14, 4))

finalizar()
