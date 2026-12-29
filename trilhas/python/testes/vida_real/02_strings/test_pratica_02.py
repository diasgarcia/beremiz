"""Testes da Prática 02 — Parser de Linhas de Log CSV."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/02_strings/pratica_02.py")
analisar_logs_csv = sol.analisar_logs_csv

iniciar(
    arquivo_fonte="vida_real/02_strings/pratica_02.py",
    limite_ccn=6,
    metodos=["analisar_logs_csv"],
    modo="vida_real",
)

resultado("lista vazia", [], analisar_logs_csv([]))
resultado("apenas linhas em branco", [], analisar_logs_csv(["", "   ", "\t\n"]))
resultado(
    "linha malformada ignorada",
    [],
    analisar_logs_csv(["sem_virgulas", "so_duas,colunas"]),
)
resultado(
    "uma linha simples",
    [
        {
            "timestamp": "2026-05-10T10:00:00Z",
            "nivel": "INFO",
            "mensagem": "Servico ativo",
        }
    ],
    analisar_logs_csv(["2026-05-10T10:00:00Z,info,Servico ativo"]),
)
resultado(
    "mensagem com virgula entre aspas e espacos",
    [
        {
            "timestamp": "2026-05-10T12:01:05Z",
            "nivel": "ERROR",
            "mensagem": "Timeout ao conectar, porta 5432",
        }
    ],
    analisar_logs_csv(
        [' 2026-05-10T12:01:05Z , error , "Timeout ao conectar, porta 5432" ']
    ),
)
resultado(
    "aspas escapadas dentro da mensagem",
    [
        {
            "timestamp": "2026-05-10T12:02:00Z",
            "nivel": "WARN",
            "mensagem": 'Chave "api_key" ausente',
        }
    ],
    analisar_logs_csv(['2026-05-10T12:02:00Z,Warn,"Chave ""api_key"" ausente"']),
)

entrada = [
    "2026-05-10T12:00:00Z,info,Servidor iniciado",
    "   ",
    "linha_incompleta,debug",
    '2026-05-10T12:01:05Z, error , "Falha, tentativa 1"',
    "2026-05-10T12:02:00Z,DEBUG,Cache aquecido",
]
esperado_misto = [
    {
        "timestamp": "2026-05-10T12:00:00Z",
        "nivel": "INFO",
        "mensagem": "Servidor iniciado",
    },
    {
        "timestamp": "2026-05-10T12:01:05Z",
        "nivel": "ERROR",
        "mensagem": "Falha, tentativa 1",
    },
    {
        "timestamp": "2026-05-10T12:02:00Z",
        "nivel": "DEBUG",
        "mensagem": "Cache aquecido",
    },
]
resultado("lote misto com vazias e invalidas", esperado_misto, analisar_logs_csv(entrada))
resultado("entrada preservada", 5, len(entrada))

resultado(
    "mensagem vazia valida",
    [{"timestamp": "2026-05-10T13:00:00Z", "nivel": "INFO", "mensagem": ""}],
    analisar_logs_csv(["2026-05-10T13:00:00Z,INFO,"]),
)

pequeno = ['2026-05-10T12:00:00Z,info,"Evento, numero ' + str(i) + '"' for i in range(500)]
grande = ['2026-05-10T12:00:00Z,info,"Evento, numero ' + str(i) + '"' for i in range(5_000)]
escala("n=500", 500, lambda: analisar_logs_csv(pequeno))
escala("n=5000", 5_000, lambda: analisar_logs_csv(grande))

finalizar()
