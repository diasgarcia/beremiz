"""Testes da Prática 01 — Orquestrador de Build e Dependências de Pacotes."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/11_grafos/pratica_01.py")
planejar_build = sol.planejar_build

iniciar(
    arquivo_fonte="vida_real/11_grafos/pratica_01.py",
    limite_ccn=8,
    metodos=["planejar_build"],
    modo="vida_real",
)

resultado("dicionario vazio", [], planejar_build({}))
resultado("pacote unico isolado", ["core"], planejar_build({"core": []}))
resultado(
    "multiplos pacotes independentes ordem alfabetica",
    ["alpha", "beta", "gamma"],
    planejar_build({"gamma": [], "alpha": [], "beta": []}),
)

exemplo_app = {"app": ["api", "ui"], "api": ["db"], "ui": []}
copia_controle = {k: list(v) for k, v in exemplo_app.items()}
resultado(
    "grafo com dependencia implicita db",
    ["db", "ui", "api", "app"],
    planejar_build(exemplo_app),
)
resultado("entrada preservada sem mutacao", copia_controle, exemplo_app)

resultado(
    "diamante de pacotes",
    ["core", "auth", "billing", "gateway"],
    planejar_build(
        {
            "gateway": ["billing", "auth"],
            "auth": ["core"],
            "billing": ["core"],
            "core": [],
        }
    ),
)
resultado(
    "componentes desconexos",
    ["base_a", "base_b", "svc_a", "svc_b"],
    planejar_build(
        {
            "svc_b": ["base_b"],
            "svc_a": ["base_a"],
            "base_b": [],
            "base_a": [],
        }
    ),
)
resultado(
    "dependencia circular direta retorna None",
    None,
    planejar_build({"a": ["b"], "b": ["a"]}),
)
resultado(
    "auto dependencia retorna None",
    None,
    planejar_build({"self_pkg": ["self_pkg"]}),
)
resultado(
    "ciclo indireto de tres pacotes retorna None",
    None,
    planejar_build({"app": ["a"], "a": ["b"], "b": ["c"], "c": ["a"]}),
)
resultado(
    "dependencias repetidas na mesma lista",
    ["lib", "app"],
    planejar_build({"app": ["lib", "lib"], "lib": []}),
)

deps_peq = {f"pkg_{i:05d}": ([] if i == 0 else [f"pkg_{i - 1:05d}"]) for i in range(500)}
deps_grd = {f"pkg_{i:05d}": ([] if i == 0 else [f"pkg_{i - 1:05d}"]) for i in range(5_000)}
escala("n=500", 500, lambda: planejar_build(deps_peq))
escala("n=5000", 5_000, lambda: planejar_build(deps_grd))

finalizar()
