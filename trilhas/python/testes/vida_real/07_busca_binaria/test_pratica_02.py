"""Testes da Prática 02 — Git Bisect Simplificado."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/07_busca_binaria/pratica_02.py")
encontrar_primeiro_commit_quebrado = sol.encontrar_primeiro_commit_quebrado

iniciar(
    arquivo_fonte="vida_real/07_busca_binaria/pratica_02.py",
    limite_ccn=5,
    metodos=["encontrar_primeiro_commit_quebrado"],
    modo="vida_real",
)

resultado("lista vazia", None, encontrar_primeiro_commit_quebrado([], lambda _: True))
resultado("unico commit quebrado", "a1", encontrar_primeiro_commit_quebrado(["a1"], lambda _: True))
resultado("unico commit saudavel", None, encontrar_primeiro_commit_quebrado(["a1"], lambda _: False))
resultado(
    "quebra no primeiro commit",
    "c1",
    encontrar_primeiro_commit_quebrado(["c1", "c2", "c3", "c4"], lambda _: True),
)
resultado(
    "quebra no ultimo commit",
    "c4",
    encontrar_primeiro_commit_quebrado(["c1", "c2", "c3", "c4"], lambda c: c == "c4"),
)
resultado(
    "quebra no meio",
    "c3",
    encontrar_primeiro_commit_quebrado(["c1", "c2", "c3", "c4", "c5"], lambda c: c >= "c3"),
)
resultado(
    "nenhum commit quebrado",
    None,
    encontrar_primeiro_commit_quebrado(["c1", "c2", "c3"], lambda _: False),
)
resultado(
    "dois commits quebra no segundo",
    "b",
    encontrar_primeiro_commit_quebrado(["a", "b"], lambda c: c == "b"),
)

chamadas = 0
historico = [f"commit-{i:05d}" for i in range(10_000)]


def _predicado_contado(commit: str) -> bool:
    global chamadas
    chamadas += 1
    return commit >= "commit-07321"


resultado("commit encontrado em 10k", "commit-07321", encontrar_primeiro_commit_quebrado(historico, _predicado_contado))
resultado("numero de chamadas logaritmico (<= 20)", True, chamadas <= 20)

commits_pequenos = [f"c{i:06d}" for i in range(2_000)]
commits_grandes = [f"c{i:06d}" for i in range(20_000)]
escala("n=2000", 2_000, lambda: encontrar_primeiro_commit_quebrado(commits_pequenos, lambda c: c >= "c001500"))
escala("n=20000", 20_000, lambda: encontrar_primeiro_commit_quebrado(commits_grandes, lambda c: c >= "c015000"))

finalizar()
