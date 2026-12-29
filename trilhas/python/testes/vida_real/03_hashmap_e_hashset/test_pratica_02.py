"""Testes da Prática 02 — Reconciliação de Pagamentos e Idempotência."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/03_hashmap_e_hashset/pratica_02.py")
reconciliar_pagamentos = sol.reconciliar_pagamentos

iniciar(
    arquivo_fonte="vida_real/03_hashmap_e_hashset/pratica_02.py",
    limite_ccn=7,
    metodos=["reconciliar_pagamentos"],
    modo="vida_real",
)

resultado(
    "ambas vazias",
    {
        "duplicados_banco": [],
        "duplicados_gateway": [],
        "conciliados": [],
        "somente_banco": [],
        "somente_gateway": [],
    },
    reconciliar_pagamentos([], []),
)
resultado(
    "somente banco preenchido",
    {
        "duplicados_banco": ["tx-1"],
        "duplicados_gateway": [],
        "conciliados": [],
        "somente_banco": ["tx-1", "tx-2"],
        "somente_gateway": [],
    },
    reconciliar_pagamentos(["tx-2", "tx-1", "tx-1"], []),
)
resultado(
    "somente gateway preenchido",
    {
        "duplicados_banco": [],
        "duplicados_gateway": ["gw-9"],
        "conciliados": [],
        "somente_banco": [],
        "somente_gateway": ["gw-8", "gw-9"],
    },
    reconciliar_pagamentos([], ["gw-9", "gw-8", "gw-9"]),
)
resultado(
    "reconciliacao perfeita sem duplicados",
    {
        "duplicados_banco": [],
        "duplicados_gateway": [],
        "conciliados": ["tx-1", "tx-2", "tx-3"],
        "somente_banco": [],
        "somente_gateway": [],
    },
    reconciliar_pagamentos(["tx-3", "tx-1", "tx-2"], ["tx-2", "tx-3", "tx-1"]),
)
resultado(
    "misto com duplicados nas duas pontas",
    {
        "duplicados_banco": ["tx-2"],
        "duplicados_gateway": ["tx-4"],
        "conciliados": ["tx-3"],
        "somente_banco": ["tx-1", "tx-2"],
        "somente_gateway": ["tx-4"],
    },
    reconciliar_pagamentos(
        ["tx-2", "tx-1", "tx-2", "tx-3"],
        ["tx-3", "tx-4", "tx-4"],
    ),
)
resultado(
    "duplicado conciliado em ambos",
    {
        "duplicados_banco": ["tx-9"],
        "duplicados_gateway": ["tx-9"],
        "conciliados": ["tx-9"],
        "somente_banco": [],
        "somente_gateway": [],
    },
    reconciliar_pagamentos(["tx-9", "tx-9", "tx-9"], ["tx-9", "tx-9"]),
)
resultado(
    "sem intersecao",
    {
        "duplicados_banco": [],
        "duplicados_gateway": [],
        "conciliados": [],
        "somente_banco": ["a", "b"],
        "somente_gateway": ["c", "d"],
    },
    reconciliar_pagamentos(["b", "a"], ["d", "c"]),
)

banco_in = ["tx-2", "tx-1"]
gateway_in = ["tx-1", "tx-3"]
resultado(
    "preserva entradas",
    {
        "duplicados_banco": [],
        "duplicados_gateway": [],
        "conciliados": ["tx-1"],
        "somente_banco": ["tx-2"],
        "somente_gateway": ["tx-3"],
    },
    reconciliar_pagamentos(banco_in, gateway_in),
)
resultado("ids_banco intacto", ["tx-2", "tx-1"], banco_in)
resultado("ids_gateway intacto", ["tx-1", "tx-3"], gateway_in)

peq_b = [f"tx-{i:05d}" for i in range(1_000)] + ["tx-00001"]
peq_g = [f"tx-{i:05d}" for i in range(500, 1_500)] + ["tx-00999"]
grd_b = [f"tx-{i:05d}" for i in range(10_000)] + ["tx-00001"]
grd_g = [f"tx-{i:05d}" for i in range(5_000, 15_000)] + ["tx-09999"]
escala("n=1000", 1_000, lambda: reconciliar_pagamentos(peq_b, peq_g))
escala("n=10000", 10_000, lambda: reconciliar_pagamentos(grd_b, grd_g))

finalizar()
