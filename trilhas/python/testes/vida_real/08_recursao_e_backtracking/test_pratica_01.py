"""Testes da Prática 01 — Achatamento de Payload JSON Aninhado."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/08_recursao_e_backtracking/pratica_01.py")
achatar_json_aninhado = sol.achatar_json_aninhado

iniciar(
    arquivo_fonte="vida_real/08_recursao_e_backtracking/pratica_01.py",
    limite_ccn=8,
    metodos=["achatar_json_aninhado", "_percorrer", "_juntar_chave"],
    modo="vida_real",
)

resultado("dicionario vazio", {}, achatar_json_aninhado({}))
resultado("lista vazia na raiz", {}, achatar_json_aninhado([]))
resultado("plano simples", {"a": 1, "b": "ok"}, achatar_json_aninhado({"a": 1, "b": "ok"}))
resultado(
    "aninhamento de dicionarios",
    {"usuario.nome": "Ana", "usuario.endereco.cidade": "Recife"},
    achatar_json_aninhado({"usuario": {"nome": "Ana", "endereco": {"cidade": "Recife"}}}),
)
resultado(
    "lista dentro de dicionario",
    {"tags.0": "py", "tags.1": "algo"},
    achatar_json_aninhado({"tags": ["py", "algo"]}),
)
resultado(
    "lista de dicionarios",
    {"itens.0.id": 10, "itens.1.id": 20},
    achatar_json_aninhado({"itens": [{"id": 10}, {"id": 20}]}),
)
resultado(
    "lista na raiz",
    {"0": "x", "1.y": True},
    achatar_json_aninhado(["x", {"y": True}]),
)
resultado(
    "colecoes vazias internas preservadas",
    {"meta": {}, "erros": [], "ativo": False, "nulo": None},
    achatar_json_aninhado({"meta": {}, "erros": [], "ativo": False, "nulo": None}),
)
resultado(
    "separador customizado",
    {"api/v1/timeout": 30},
    achatar_json_aninhado({"api": {"v1": {"timeout": 30}}}, separador="/"),
)

original = {"a": {"b": [1, 2]}}
saida = achatar_json_aninhado(original)
resultado("resultado misto", {"a.b.0": 1, "a.b.1": 2}, saida)
resultado("entrada preservada", {"a": {"b": [1, 2]}}, original)

pequeno = {f"k{i}": {"v": [i, i + 1]} for i in range(100)}
grande = {f"k{i}": {"v": [i, i + 1]} for i in range(1_000)}
escala("n=100", 100, lambda: achatar_json_aninhado(pequeno))
escala("n=1000", 1_000, lambda: achatar_json_aninhado(grande))

finalizar()
