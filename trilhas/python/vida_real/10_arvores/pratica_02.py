"""Prática 02 — Motor de Regras e Feature Flags (AST Booleana)

Enunciado:
Um serviço de feature flags avalia regras de ativação representadas como uma
árvore de expressões (AST) em dicionários, comparando contra um contexto do
usuário (dict[str, Any]). Implemente a função avaliar_regra(no, contexto), que
retorna True ou False conforme os tipos de nó abaixo:
  - {"op": "AND", "filhos": [no1, no2, ...]}: True se todos os filhos forem True
  - {"op": "OR", "filhos": [no1, no2, ...]}: True se ao menos um filho for True
  - {"op": "NOT", "filho": subno}: negação booleana do filho
  - {"op": "EQ", "campo": str, "valor": Any}: contexto.get(campo) == valor
  - {"op": "GT", "campo": str, "valor": int | float}: campo presente, numérico e > valor
  - {"op": "LT", "campo": str, "valor": int | float}: campo presente, numérico e < valor
  - {"op": "IN", "campo": str, "valores": list}: contexto.get(campo) in valores
  - {"op": "FLAG", "campo": str}: bool(contexto.get(campo, False))
Use pattern matching (match/case) e all/any com curto-circuito. Se o operador
for desconhecido, levante ValueError.

Exemplos:
    avaliar_regra({"op": "EQ", "campo": "plano", "valor": "pro"}, {"plano": "pro"}) -> True
    avaliar_regra(
        {"op": "AND", "filhos": [
            {"op": "EQ", "campo": "pais", "valor": "BR"},
            {"op": "GT", "campo": "idade", "valor": 17},
        ]},
        {"pais": "BR", "idade": 25},
    ) -> True

Restrições:
    1 <= número de nós na regra <= 10_000
    Não modifique a árvore de regra nem o dicionário de contexto.
    Se um campo numérico em GT/LT estiver ausente ou não for int/float (ou for bool),
    a folha deve retornar False sem levantar exceção.
    Modo vida_real: biblioteca padrão liberada (match/case, all, any).

Complexidade esperada:
    Tempo: O(n) no pior caso (curto-circuito pode encerrar antes).
    Espaço extra: O(h) — profundidade da árvore de regras.
"""

from __future__ import annotations

from typing import Any


def _eh_numero(valor: Any) -> bool:
    return isinstance(valor, (int, float)) and not isinstance(valor, bool)


def _comparar_numerico(
    contexto: dict[str, Any],
    campo: str,
    limite: Any,
    maior_que: bool,
) -> bool:
    atual = contexto.get(campo)
    if not _eh_numero(atual):
        return False
    return atual > limite if maior_que else atual < limite


def _avaliar_folha(no: dict[str, Any], contexto: dict[str, Any]) -> bool:
    match no:
        case {"op": "EQ", "campo": str(campo), "valor": esperado}:
            return campo in contexto and contexto[campo] == esperado
        case {"op": "GT", "campo": str(campo), "valor": limite}:
            return _comparar_numerico(contexto, campo, limite, maior_que=True)
        case {"op": "LT", "campo": str(campo), "valor": limite}:
            return _comparar_numerico(contexto, campo, limite, maior_que=False)
        case {"op": "IN", "campo": str(campo), "valores": list(valores)}:
            return campo in contexto and contexto[campo] in valores
        case {"op": "FLAG", "campo": str(campo)}:
            return bool(contexto.get(campo, False))
        case _:
            raise ValueError(f"Operador de regra inválido: {no.get('op')!r}")


def avaliar_regra(no: dict[str, Any], contexto: dict[str, Any]) -> bool:
    """Avalia uma árvore de regras booleanas (AST) contra o contexto informado."""

    match no:
        case {"op": "AND", "filhos": list(filhos)}:
            return all(avaliar_regra(filho, contexto) for filho in filhos)
        case {"op": "OR", "filhos": list(filhos)}:
            return any(avaliar_regra(filho, contexto) for filho in filhos)
        case {"op": "NOT", "filho": dict(filho)}:
            return not avaliar_regra(filho, contexto)
        case _:
            return _avaliar_folha(no, contexto)
