"""Testes da Prática 01 — Menu Hierárquico a partir de Registros Planos."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/10_arvores/pratica_01.py")
construir_arvore_categorias = sol.construir_arvore_categorias

iniciar(
    arquivo_fonte="vida_real/10_arvores/pratica_01.py",
    limite_ccn=8,
    metodos=["construir_arvore_categorias"],
    modo="vida_real",
)

resultado("lista vazia", [], construir_arvore_categorias([]))
resultado(
    "categoria unica raiz",
    [{"id": 1, "nome": "Livros", "filhos": []}],
    construir_arvore_categorias([{"id": 1, "nome": "Livros", "pai_id": None}]),
)

entrada_fora_ordem = [
    {"id": 2, "nome": "Notebooks", "pai_id": 1},
    {"id": 1, "nome": "Eletrônicos", "pai_id": None},
]
copia_controle = [dict(item) for item in entrada_fora_ordem]
resultado(
    "filho antes do pai",
    [
        {
            "id": 1,
            "nome": "Eletrônicos",
            "filhos": [{"id": 2, "nome": "Notebooks", "filhos": []}],
        }
    ],
    construir_arvore_categorias(entrada_fora_ordem),
)
resultado("entrada preservada sem mutacao", copia_controle, entrada_fora_ordem)

resultado(
    "tres niveis e multiplos irmaos",
    [
        {
            "id": 1,
            "nome": "Tecnologia",
            "filhos": [
                {
                    "id": 2,
                    "nome": "Computadores",
                    "filhos": [
                        {"id": 4, "nome": "Ultrabooks", "filhos": []},
                        {"id": 5, "nome": "Desktops", "filhos": []},
                    ],
                },
                {"id": 3, "nome": "Celulares", "filhos": []},
            ],
        }
    ],
    construir_arvore_categorias(
        [
            {"id": 1, "nome": "Tecnologia", "pai_id": None},
            {"id": 2, "nome": "Computadores", "pai_id": 1},
            {"id": 3, "nome": "Celulares", "pai_id": 1},
            {"id": 4, "nome": "Ultrabooks", "pai_id": 2},
            {"id": 5, "nome": "Desktops", "pai_id": 2},
        ]
    ),
)

resultado(
    "multiplas raizes preservando ordem",
    [
        {"id": 10, "nome": "Casa", "filhos": [{"id": 11, "nome": "Cozinha", "filhos": []}]},
        {"id": 20, "nome": "Esporte", "filhos": []},
    ],
    construir_arvore_categorias(
        [
            {"id": 10, "nome": "Casa", "pai_id": None},
            {"id": 20, "nome": "Esporte", "pai_id": None},
            {"id": 11, "nome": "Cozinha", "pai_id": 10},
        ]
    ),
)

resultado(
    "registro orfao promovido a raiz",
    [
        {"id": 5, "nome": "Legado", "filhos": [{"id": 6, "nome": "Sublegado", "filhos": []}]},
    ],
    construir_arvore_categorias(
        [
            {"id": 5, "nome": "Legado", "pai_id": 999},
            {"id": 6, "nome": "Sublegado", "pai_id": 5},
        ]
    ),
)

resultado(
    "cadeia invertida profunda",
    [
        {
            "id": 1,
            "nome": "N1",
            "filhos": [
                {
                    "id": 2,
                    "nome": "N2",
                    "filhos": [
                        {"id": 3, "nome": "N3", "filhos": [{"id": 4, "nome": "N4", "filhos": []}]}
                    ],
                }
            ],
        }
    ],
    construir_arvore_categorias(
        [
            {"id": 4, "nome": "N4", "pai_id": 3},
            {"id": 3, "nome": "N3", "pai_id": 2},
            {"id": 2, "nome": "N2", "pai_id": 1},
            {"id": 1, "nome": "N1", "pai_id": None},
        ]
    ),
)

resultado(
    "id zero como raiz valida",
    [{"id": 0, "nome": "RaizZero", "filhos": [{"id": 1, "nome": "FilhoDeZero", "filhos": []}]}],
    construir_arvore_categorias(
        [
            {"id": 0, "nome": "RaizZero", "pai_id": None},
            {"id": 1, "nome": "FilhoDeZero", "pai_id": 0},
        ]
    ),
)

pequeno = [
    {"id": i, "nome": f"Cat {i}", "pai_id": None if i == 0 else (i - 1) // 2}
    for i in range(1_000)
]
grande = [
    {"id": i, "nome": f"Cat {i}", "pai_id": None if i == 0 else (i - 1) // 2}
    for i in range(10_000)
]
escala("n=1000", 1_000, lambda: construir_arvore_categorias(pequeno))
escala("n=10000", 10_000, lambda: construir_arvore_categorias(grande))

finalizar()
