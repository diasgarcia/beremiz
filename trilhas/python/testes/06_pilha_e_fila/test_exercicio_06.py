"""Testes do Exercício 06 — Min Stack (LeetCode 155)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/06_pilha_e_fila/exercicio_06.py")
MinStack = sol.MinStack

iniciar(
    arquivo_fonte="exercicios/06_pilha_e_fila/exercicio_06.py",
    limite_ccn=6,
    metodos=["push", "pop", "top", "get_min"],
    modo="fundamentos",
)

vazia = MinStack()
vazia.pop()
resultado("top em pilha vazia", None, vazia.top())
resultado("get_min em pilha vazia", None, vazia.get_min())

ex = MinStack()
ex.push(-2)
ex.push(0)
ex.push(-3)
resultado("exemplo LeetCode min inicial", -3, ex.get_min())
ex.pop()
resultado("exemplo LeetCode top apos pop", 0, ex.top())
resultado("exemplo LeetCode min apos pop", -2, ex.get_min())

dups = MinStack()
dups.push(2)
dups.push(0)
dups.push(3)
dups.push(0)
resultado("min com duplicados", 0, dups.get_min())
dups.pop()
resultado("min mantido apos remover primeiro zero", 0, dups.get_min())
dups.pop()
resultado("min ainda zero apos remover 3", 0, dups.get_min())
dups.pop()
resultado("min volta para 2 apos remover segundo zero", 2, dups.get_min())

dec = MinStack()
for v in [10, 8, 5, 1]:
    dec.push(v)
resultado("sequencia decrescente min", 1, dec.get_min())
dec.pop()
resultado("decrescente apos 1 pop", 5, dec.get_min())
dec.pop()
dec.pop()
dec.pop()
resultado("esvaziada volta para None", None, dec.get_min())
dec.push(-10**9)
resultado("reinsercao apos esvaziar", -(10**9), dec.get_min())


def _rodar_escala(n: int) -> int | None:
    pilha = MinStack()
    for i in range(n):
        pilha.push(n - i)
    for _ in range(n // 2):
        pilha.pop()
    return pilha.get_min()


escala("n=2000", 2_000, lambda: _rodar_escala(2_000))
escala("n=20000", 20_000, lambda: _rodar_escala(20_000))

finalizar()
