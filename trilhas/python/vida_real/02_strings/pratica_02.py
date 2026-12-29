"""Prática 02 — Parser de Linhas de Log CSV

Enunciado:
Um coletor de observabilidade exporta eventos de aplicação em linhas no
formato CSV com três colunas: timestamp, nivel e mensagem. Alguns eventos
trazem vírgulas dentro da mensagem (entre aspas duplas), espaços extras ao
redor das colunas, níveis em minúsculas ou linhas em branco intercaladas.
Implemente a função analisar_logs_csv(linhas), que recebe uma lista de
linhas de texto e devolve uma lista de dicionários, cada um com as chaves
exatas:
  timestamp: primeiro campo sem espaços nas bordas;
  nivel: segundo campo sem espaços nas bordas e em MAIÚSCULAS;
  mensagem: terceiro campo sem espaços nas bordas.
Regras:
  - ignore linhas vazias ou compostas apenas por espaços;
  - ignore linhas malformadas que tenham menos de 3 colunas após o parse CSV;
  - preserve a ordem original das linhas válidas e não modifique a lista de
    entrada.

Exemplos:
    analisar_logs_csv([]) -> []
    analisar_logs_csv([
        '2026-05-10T12:00:00Z,info,Servidor iniciado',
        '  ',
        '2026-05-10T12:01:05Z, error , "Timeout ao conectar, porta 5432"',
    ]) -> [
        {
            "timestamp": "2026-05-10T12:00:00Z",
            "nivel": "INFO",
            "mensagem": "Servidor iniciado",
        },
        {
            "timestamp": "2026-05-10T12:01:05Z",
            "nivel": "ERROR",
            "mensagem": "Timeout ao conectar, porta 5432",
        },
    ]

Restrições:
    0 <= len(linhas) <= 50_000
    Não modifique a lista recebida.
    Use csv.reader (com skipinitialspace=True) para suportar aspas e vírgulas
    internas com segurança.
    Modo vida_real: a biblioteca padrão está liberada.

Complexidade esperada:
    Tempo: O(T), onde T é o total de caracteres de todas as linhas.
    Espaço extra: O(T) — lista de registros devolvida.
"""

from __future__ import annotations

import csv


def analisar_logs_csv(linhas: list[str]) -> list[dict[str, str]]:
    """Faz o parse de linhas CSV de log em dicionários estruturados."""

    nao_vazias = (linha for linha in linhas if linha.strip())
    registros: list[dict[str, str]] = []
    for campos in csv.reader(nao_vazias, skipinitialspace=True):
        if len(campos) < 3:
            continue
        registros.append(
            {
                "timestamp": campos[0].strip(),
                "nivel": campos[1].strip().upper(),
                "mensagem": campos[2].strip(),
            }
        )
    return registros
