"""Testes da Prática 03 — Índice Invertido de Catálogo por Tags."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/03_hashmap_e_hashset/pratica_03.py")
construir_indice_tags = sol.construir_indice_tags

iniciar(
    arquivo_fonte="vida_real/03_hashmap_e_hashset/pratica_03.py",
    limite_ccn=6,
    metodos=["construir_indice_tags"],
    modo="vida_real",
)

resultado("lista vazia", {}, construir_indice_tags([]))
resultado("documentos sem tags", {}, construir_indice_tags([("doc-1", []), ("doc-2", ["", "   "])]))
resultado(
    "um documento uma tag",
    {"python": ["doc-1"]},
    construir_indice_tags([("doc-1", ["Python"])]),
)
resultado(
    "exemplo completo com normalizacao e deduplicacao",
    {
        "python": ["doc-1", "doc-2"],
        "algoritmos": ["doc-2"],
        "hashmap": ["doc-1"],
    },
    construir_indice_tags(
        [
            ("doc-2", ["Python", " algoritmos ", "python"]),
            ("doc-1", ["python", "HashMap", ""]),
        ]
    ),
)
resultado(
    "doc_id repetido na entrada deduplicado",
    {"backend": ["doc-1"], "api": ["doc-1"]},
    construir_indice_tags(
        [
            ("doc-1", ["backend"]),
            ("doc-1", ["BACKEND", "api"]),
        ]
    ),
)
resultado(
    "tags unicode com acento",
    {"lógica": ["d1", "d2"], "dados": ["d2"]},
    construir_indice_tags(
        [
            ("d2", ["Lógica", "dados"]),
            ("d1", [" lógica "]),
        ]
    ),
)
resultado(
    "ordenacao deterministica de multiplos docs",
    {"comum": ["a", "b", "c", "d"]},
    construir_indice_tags(
        [
            ("d", ["comum"]),
            ("b", ["comum"]),
            ("a", ["comum"]),
            ("c", ["comum"]),
        ]
    ),
)
resultado(
    "retorno eh dict comum nao defaultdict",
    dict,
    type(construir_indice_tags([("d1", ["tag"])])),
)

entrada = [("doc-2", ["Python"]), ("doc-1", ["Python"])]
resultado("preserva entrada", {"python": ["doc-1", "doc-2"]}, construir_indice_tags(entrada))
resultado("entrada intacta", [("doc-2", ["Python"]), ("doc-1", ["Python"])], entrada)

pequeno = [(f"doc-{i:04d}", ["tag-a", f"grupo-{i % 20}"]) for i in range(500)]
grande = [(f"doc-{i:04d}", ["tag-a", f"grupo-{i % 20}"]) for i in range(5_000)]
escala("n=500", 500, lambda: construir_indice_tags(pequeno))
escala("n=5000", 5_000, lambda: construir_indice_tags(grande))

finalizar()
