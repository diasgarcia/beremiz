"""Prática 03 — Mascaramento de Dados Sensíveis em Logs

Enunciado:
Antes de enviar logs de auditoria para um sistema externo, um filtro de
privacidade precisa mascarar dados pessoais sem destruir o contexto da
mensagem. Implemente a função mascarar_dados_sensiveis(texto), que devolve
uma nova string aplicando as três máscaras abaixo:
  1. E-mails (usuario@dominio.tld): preserve apenas o primeiro caractere da
     parte local seguido de "***@" e o domínio intacto
     (ex.: "ana.silva@empresa.com" -> "a***@empresa.com").
  2. CPFs formatados (NNN.NNN.NNN-NN): substitua os nove primeiros dígitos
     por asteriscos preservando os dois dígitos verificadores
     (ex.: "123.456.789-01" -> "***.***.***-01").
  3. Cartões formatados em quatro blocos de 4 dígitos separados por espaço ou
     hífen (NNNN NNNN NNNN NNNN ou NNNN-NNNN-NNNN-NNNN): preserve o
     separador e os últimos 4 dígitos, trocando os três primeiros blocos por
     "****" (ex.: "4111-2222-3333-4444" -> "****-****-****-4444").
Trechos que não correspondam a nenhum desses padrões devem permanecer
intactos.

Exemplos:
    mascarar_dados_sensiveis("") -> ""
    mascarar_dados_sensiveis("Login ok sem dados sensiveis")
        -> "Login ok sem dados sensiveis"
    mascarar_dados_sensiveis("Usuario ana.silva@empresa.com autenticou")
        -> "Usuario a***@empresa.com autenticou"
    mascarar_dados_sensiveis("CPF 123.456.789-01 validado")
        -> "CPF ***.***.***-01 validado"
    mascarar_dados_sensiveis("Cartao 4111 2222 3333 4444 aprovado")
        -> "Cartao **** **** **** 4444 aprovado"

Restrições:
    0 <= len(texto) <= 100_000
    Compile as expressões regulares uma vez fora da função.
    Não altere números curtos, versões (ex.: 1.2.3) ou texto comum.
    Modo vida_real: a biblioteca padrão está liberada.

Complexidade esperada:
    Tempo: O(n) — três passadas lineares com regex sem backtracking ambíguo.
    Espaço extra: O(n) — nova string mascarada.
"""

from __future__ import annotations

import re

_PADRAO_EMAIL = re.compile(
    r"\b([A-Za-z0-9._%+-])[A-Za-z0-9._%+-]*@([A-Za-z0-9.-]+\.[A-Za-z]{2,})\b"
)
_PADRAO_CPF = re.compile(r"\b\d{3}\.\d{3}\.\d{3}-(\d{2})\b")
_PADRAO_CARTAO = re.compile(r"\b\d{4}([ -])\d{4}\1\d{4}\1(\d{4})\b")


def mascarar_dados_sensiveis(texto: str) -> str:
    """Mascara e-mails, CPFs formatados e cartões de crédito em texto de log."""

    mascarado: str = _PADRAO_EMAIL.sub(r"\1***@\2", texto)
    mascarado = _PADRAO_CPF.sub(r"***.***.***-\1", mascarado)
    return _PADRAO_CARTAO.sub(r"****\1****\1****\1\2", mascarado)
