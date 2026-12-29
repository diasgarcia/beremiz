"""Testes da Prática 03 — Analisador de Espaço em Disco Hierárquico."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/10_arvores/pratica_03.py")
analisar_diretorio = sol.analisar_diretorio

iniciar(
    arquivo_fonte="vida_real/10_arvores/pratica_03.py",
    limite_ccn=8,
    metodos=["analisar_diretorio", "_percorrer"],
    modo="vida_real",
)

resultado(
    "diretorio vazio",
    {"tamanho_total": 0, "total_arquivos": 0, "arquivos_grandes": []},
    analisar_diretorio({"tipo": "diretorio", "nome": "app", "filhos": []}, 100),
)
resultado(
    "apenas um arquivo na raiz abaixo do limite",
    {"tamanho_total": 50, "total_arquivos": 1, "arquivos_grandes": []},
    analisar_diretorio({"tipo": "arquivo", "nome": "readme.md", "tamanho": 50}, 100),
)
resultado(
    "apenas um arquivo na raiz exatamente no limite",
    {
        "tamanho_total": 100,
        "total_arquivos": 1,
        "arquivos_grandes": [("readme.md", 100)],
    },
    analisar_diretorio({"tipo": "arquivo", "nome": "readme.md", "tamanho": 100}, 100),
)

arvore_app = {
    "tipo": "diretorio",
    "nome": "app",
    "filhos": [
        {"tipo": "arquivo", "nome": "main.py", "tamanho": 500},
        {
            "tipo": "diretorio",
            "nome": "logs",
            "filhos": [
                {"tipo": "arquivo", "nome": "err.log", "tamanho": 2_000},
                {"tipo": "arquivo", "nome": "access.log", "tamanho": 5_000},
            ],
        },
        {
            "tipo": "diretorio",
            "nome": "cache",
            "filhos": [
                {"tipo": "arquivo", "nome": "dump.bin", "tamanho": 2_000},
                {"tipo": "diretorio", "nome": "vazio", "filhos": []},
            ],
        },
    ],
}
resultado(
    "hierarquia completa com empate de tamanho",
    {
        "tamanho_total": 9_500,
        "total_arquivos": 4,
        "arquivos_grandes": [
            ("app/logs/access.log", 5_000),
            ("app/cache/dump.bin", 2_000),
            ("app/logs/err.log", 2_000),
        ],
    },
    analisar_diretorio(arvore_app, 1_000),
)

resultado(
    "limite zero retorna todos os arquivos",
    {
        "tamanho_total": 9_500,
        "total_arquivos": 4,
        "arquivos_grandes": [
            ("app/logs/access.log", 5_000),
            ("app/cache/dump.bin", 2_000),
            ("app/logs/err.log", 2_000),
            ("app/main.py", 500),
        ],
    },
    analisar_diretorio(arvore_app, 0),
)

resultado(
    "raiz absoluta com barra inicial sem duplicacao",
    {
        "tamanho_total": 300,
        "total_arquivos": 1,
        "arquivos_grandes": [("/var/log/sys.log", 300)],
    },
    analisar_diretorio(
        {
            "tipo": "diretorio",
            "nome": "/",
            "filhos": [
                {
                    "tipo": "diretorio",
                    "nome": "var",
                    "filhos": [
                        {
                            "tipo": "diretorio",
                            "nome": "log",
                            "filhos": [{"tipo": "arquivo", "nome": "sys.log", "tamanho": 300}],
                        }
                    ],
                }
            ],
        },
        200,
    ),
)

resultado(
    "subdiretorios aninhados vazios",
    {"tamanho_total": 0, "total_arquivos": 0, "arquivos_grandes": []},
    analisar_diretorio(
        {
            "tipo": "diretorio",
            "nome": "root",
            "filhos": [
                {"tipo": "diretorio", "nome": "a", "filhos": [{"tipo": "diretorio", "nome": "b", "filhos": []}]}
            ],
        },
        1,
    ),
)

resultado(
    "arquivo de zero bytes com limite zero",
    {
        "tamanho_total": 0,
        "total_arquivos": 1,
        "arquivos_grandes": [("dir/empty.txt", 0)],
    },
    analisar_diretorio(
        {
            "tipo": "diretorio",
            "nome": "dir",
            "filhos": [{"tipo": "arquivo", "nome": "empty.txt", "tamanho": 0}],
        },
        0,
    ),
)


def montar_diretorio_grande(pastas: int, arquivos_por_pasta: int) -> dict[str, object]:
    return {
        "tipo": "diretorio",
        "nome": "storage",
        "filhos": [
            {
                "tipo": "diretorio",
                "nome": f"p{p}",
                "filhos": [
                    {"tipo": "arquivo", "nome": f"f{a}.dat", "tamanho": (a * 17) % 1000}
                    for a in range(arquivos_por_pasta)
                ],
            }
            for p in range(pastas)
        ],
    }


dir_pequeno = montar_diretorio_grande(20, 50)   # 1000 arquivos
dir_grande = montar_diretorio_grande(100, 100)  # 10000 arquivos
escala("n=1000", 1_000, lambda: analisar_diretorio(dir_pequeno, 950))
escala("n=10000", 10_000, lambda: analisar_diretorio(dir_grande, 950))

finalizar()
