"""Testes da Prática 01 — Histórico de Undo e Redo de Editor."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/06_pilha_e_fila/pratica_01.py")
EditorHistorico = sol.EditorHistorico

iniciar(
    arquivo_fonte="vida_real/06_pilha_e_fila/pratica_01.py",
    limite_ccn=6,
    metodos=["escrever", "desfazer", "refazer", "texto_atual"],
    modo="vida_real",
)

ed = EditorHistorico()
resultado("texto inicial vazio", "", ed.texto_atual())
ed.desfazer()
ed.refazer()
resultado("desfazer e refazer no vazio", "", ed.texto_atual())

ed.escrever("ola")
ed.escrever(" mundo")
resultado("apos duas escritas", "ola mundo", ed.texto_atual())

ed.desfazer()
resultado("apos um undo", "ola", ed.texto_atual())

ed.refazer()
resultado("apos um redo", "ola mundo", ed.texto_atual())

ed.desfazer()
ed.desfazer()
resultado("undo ate o inicio", "", ed.texto_atual())

ed.desfazer()
resultado("undo extra mantem vazio", "", ed.texto_atual())

ed.refazer()
ed.escrever("!")
resultado("nova escrita apos undo", "ola!", ed.texto_atual())

ed.refazer()
resultado("redo foi limpo pela nova escrita", "ola!", ed.texto_atual())

ed.desfazer()
resultado("undo apos bifurcacao", "ola", ed.texto_atual())


def _rodar_escala(n: int) -> str:
    editor = EditorHistorico()
    for i in range(n):
        editor.escrever("a" if i % 2 == 0 else "b")
        if i % 4 == 3:
            editor.desfazer()
    return editor.texto_atual()


escala("n=200", 200, lambda: _rodar_escala(200))
escala("n=1000", 1_000, lambda: _rodar_escala(1_000))

finalizar()
