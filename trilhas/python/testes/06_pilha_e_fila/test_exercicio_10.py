"""Testes do Exercício 10 — A Fila das Duas Pilhas."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/06_pilha_e_fila/exercicio_10.py")
FilaComPilhas = sol.FilaComPilhas

iniciar(
    arquivo_fonte="exercicios/06_pilha_e_fila/exercicio_10.py",
    limite_ccn=6,
    metodos=["enfileirar", "desenfileirar", "frente", "vazia"],
    modo="fundamentos",
)

fila = FilaComPilhas()
resultado("vazia no inicio", True, fila.vazia())
resultado("frente em fila vazia", None, fila.frente())
resultado("desenfileirar em fila vazia", None, fila.desenfileirar())

fila.enfileirar(10)
fila.enfileirar(20)
fila.enfileirar(30)
resultado("nao vazia apos enfileirar", False, fila.vazia())
resultado("frente apos tres insercoes", 10, fila.frente())
resultado("primeiro desenfileirado", 10, fila.desenfileirar())

fila.enfileirar(40)
resultado("frente preservada apos nova insercao", 20, fila.frente())
resultado("segundo desenfileirado", 20, fila.desenfileirar())
resultado("terceiro desenfileirado", 30, fila.desenfileirar())
resultado("quarto desenfileirado vindo da pilha de entrada", 40, fila.desenfileirar())
resultado("vazia apos consumir todos", True, fila.vazia())
resultado("desenfileirar apos esvaziar", None, fila.desenfileirar())

fila.enfileirar(-5)
fila.enfileirar(-5)
resultado("duplicado e negativo 1", -5, fila.desenfileirar())
resultado("duplicado e negativo 2", -5, fila.desenfileirar())
resultado("vazia novamente", True, fila.vazia())


def _rodar_escala(n: int) -> int:
    f = FilaComPilhas()
    soma = 0
    for i in range(n):
        f.enfileirar(i)
        if i % 2 == 1:
            removido = f.desenfileirar()
            if removido is not None:
                soma += removido
    while not f.vazia():
        removido = f.desenfileirar()
        if removido is not None:
            soma += removido
    return soma


escala("n=2000", 2_000, lambda: _rodar_escala(2_000))
escala("n=20000", 20_000, lambda: _rodar_escala(20_000))

finalizar()
