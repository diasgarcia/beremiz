"""Testes da Prática 02 — Motor de Regras e Feature Flags (AST Booleana)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/10_arvores/pratica_02.py")
avaliar_regra = sol.avaliar_regra

iniciar(
    arquivo_fonte="vida_real/10_arvores/pratica_02.py",
    limite_ccn=10,
    metodos=["avaliar_regra", "_avaliar_folha", "_comparar_numerico", "_eh_numero"],
    modo="vida_real",
)

resultado(
    "eq verdadeiro",
    True,
    avaliar_regra({"op": "EQ", "campo": "plano", "valor": "pro"}, {"plano": "pro"}),
)
resultado(
    "eq campo ausente mesmo com valor None",
    False,
    avaliar_regra({"op": "EQ", "campo": "plano", "valor": None}, {}),
)
resultado(
    "gt verdadeiro",
    True,
    avaliar_regra({"op": "GT", "campo": "idade", "valor": 17}, {"idade": 21}),
)
resultado(
    "gt campo ausente",
    False,
    avaliar_regra({"op": "GT", "campo": "idade", "valor": 17}, {}),
)
resultado(
    "gt com booleano nao conta como numero",
    False,
    avaliar_regra({"op": "GT", "campo": "ativo", "valor": 0}, {"ativo": True}),
)
resultado(
    "lt verdadeiro com negativo",
    True,
    avaliar_regra({"op": "LT", "campo": "saldo", "valor": 0}, {"saldo": -15.5}),
)
resultado(
    "in verdadeiro",
    True,
    avaliar_regra(
        {"op": "IN", "campo": "pais", "valores": ["BR", "PT", "AR"]},
        {"pais": "BR"},
    ),
)
resultado(
    "flag ausente vira false",
    False,
    avaliar_regra({"op": "FLAG", "campo": "beta_user"}, {}),
)
resultado(
    "not inverte flag",
    True,
    avaliar_regra(
        {"op": "NOT", "filho": {"op": "FLAG", "campo": "bloqueado"}},
        {"bloqueado": False},
    ),
)
resultado(
    "and vazio elemento neutro",
    True,
    avaliar_regra({"op": "AND", "filhos": []}, {}),
)
resultado(
    "or vazio elemento neutro",
    False,
    avaliar_regra({"op": "OR", "filhos": []}, {}),
)

regra_composta = {
    "op": "AND",
    "filhos": [
        {"op": "NOT", "filho": {"op": "FLAG", "campo": "suspenso"}},
        {
            "op": "OR",
            "filhos": [
                {"op": "EQ", "campo": "plano", "valor": "enterprise"},
                {
                    "op": "AND",
                    "filhos": [
                        {"op": "IN", "campo": "pais", "valores": ["BR", "MX"]},
                        {"op": "GT", "campo": "pedidos", "valor": 5},
                    ],
                },
            ],
        },
    ],
}
resultado(
    "regra composta enterprise liberado",
    True,
    avaliar_regra(regra_composta, {"suspenso": False, "plano": "enterprise", "pais": "US", "pedidos": 0}),
)
resultado(
    "regra composta suspenso bloqueado",
    False,
    avaliar_regra(regra_composta, {"suspenso": True, "plano": "enterprise"}),
)
resultado(
    "regra composta br com 6 pedidos liberado",
    True,
    avaliar_regra(regra_composta, {"suspenso": False, "plano": "free", "pais": "BR", "pedidos": 6}),
)

erro_levantado = False
try:
    avaliar_regra({"op": "XOR", "filhos": []}, {})
except ValueError:
    erro_levantado = True
resultado("operador desconhecido levanta ValueError", True, erro_levantado)


def construir_arvore_and(folhas: int) -> dict[str, object]:
    if folhas <= 1:
        return {"op": "FLAG", "campo": "ok"}
    metade = folhas // 2
    return {
        "op": "AND",
        "filhos": [construir_arvore_and(metade), construir_arvore_and(folhas - metade)],
    }


regra_pequena = construir_arvore_and(500)
regra_grande = construir_arvore_and(5_000)
ctx_ok = {"ok": True}
escala("n=500", 500, lambda: avaliar_regra(regra_pequena, ctx_ok))
escala("n=5000", 5_000, lambda: avaliar_regra(regra_grande, ctx_ok))

finalizar()
