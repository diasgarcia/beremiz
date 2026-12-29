"""Testes da Prática 01 — Cache LRU com OrderedDict."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/09_lista_encadeada/pratica_01.py")
executar_cache_lru = sol.executar_cache_lru

iniciar(
    arquivo_fonte="vida_real/09_lista_encadeada/pratica_01.py",
    limite_ccn=6,
    metodos=["executar_cache_lru", "_consultar", "_inserir"],
    modo="vida_real",
)

resultado("sem operacoes", [], executar_cache_lru(2, []))
resultado("capacidade zero", [None], executar_cache_lru(0, [("put", "a", 1), ("get", "a")]))
resultado("miss em cache vazio", [None], executar_cache_lru(3, [("get", "x")]))
resultado(
    "capacidade um substitui sempre",
    [10, None, 20],
    executar_cache_lru(
        1,
        [("put", "a", 10), ("get", "a"), ("put", "b", 20), ("get", "a"), ("get", "b")],
    ),
)
resultado(
    "get promove item e despeja outro",
    [1, None, 3, 1],
    executar_cache_lru(
        2,
        [
            ("put", "a", 1),
            ("put", "b", 2),
            ("get", "a"),
            ("put", "c", 3),
            ("get", "b"),
            ("get", "c"),
            ("get", "a"),
        ],
    ),
)
resultado(
    "put em chave existente atualiza valor e recencia",
    [100, None, 300],
    executar_cache_lru(
        2,
        [
            ("put", "a", 1),
            ("put", "b", 2),
            ("put", "a", 100),
            ("put", "c", 300),
            ("get", "a"),
            ("get", "b"),
            ("get", "c"),
        ],
    ),
)
resultado(
    "capacidade tres sem despejo",
    [1, 2, 3],
    executar_cache_lru(
        3,
        [("put", "a", 1), ("put", "b", 2), ("put", "c", 3), ("get", "a"), ("get", "b"), ("get", "c")],
    ),
)
resultado(
    "apenas puts retorna lista vazia",
    [],
    executar_cache_lru(2, [("put", "a", 1), ("put", "b", 2), ("put", "c", 3)]),
)

ops_p = [("put", f"k{i % 200}", i) if i % 2 == 0 else ("get", f"k{i % 200}") for i in range(1_000)]
ops_g = [("put", f"k{i % 200}", i) if i % 2 == 0 else ("get", f"k{i % 200}") for i in range(10_000)]
escala("q=1000", 1_000, lambda: executar_cache_lru(100, ops_p))
escala("q=10000", 10_000, lambda: executar_cache_lru(100, ops_g))

finalizar()
