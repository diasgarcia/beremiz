"""Testes do Exercício 04 — O Inventário de Símbolos."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_04.py")
contar_frequencias = sol.contar_frequencias

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_04.py",
    limite_ccn=4,
    metodos=["contar_frequencias"],
    modo="fundamentos",
)

resultado("lista vazia", {}, contar_frequencias([]))
resultado("unico item", {"sol": 1}, contar_frequencias(["sol"]))
resultado("todos iguais", {"x": 4}, contar_frequencias(["x", "x", "x", "x"]))
resultado("todos distintos", {"a": 1, "b": 1, "c": 1}, contar_frequencias(["a", "b", "c"]))
resultado("frequencias variadas", {"sol": 2, "lua": 1}, contar_frequencias(["sol", "lua", "sol"]))
resultado("caixa sensivel", {"Sol": 1, "sol": 2}, contar_frequencias(["Sol", "sol", "sol"]))
resultado("caracteres unicode e acentos", {"café": 2, "chá": 1, "π": 2}, contar_frequencias(["café", "π", "chá", "café", "π"]))
resultado("strings vazias contadas", {"": 3, " ": 1}, contar_frequencias(["", "", " ", ""]))
resultado("digitos como strings", {"0": 2, "-1": 1}, contar_frequencias(["0", "-1", "0"]))
resultado("chaves parecidas sem colisao", {"ab": 1, "ba": 2}, contar_frequencias(["ab", "ba", "ba"]))

entrada = ["um", "dois", "um"]
resultado("preserva entrada", {"um": 2, "dois": 1}, contar_frequencias(entrada))
resultado("entrada intacta", ["um", "dois", "um"], entrada)

pequeno = ["chave_" + str(i % 100) for i in range(2_000)]
grande = ["chave_" + str(i % 100) for i in range(20_000)]
escala("n=2000", 2_000, lambda: contar_frequencias(pequeno))
escala("n=20000", 20_000, lambda: contar_frequencias(grande))

finalizar()
