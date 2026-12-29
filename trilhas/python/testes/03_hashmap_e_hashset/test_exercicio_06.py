"""Testes do Exercício 06 — O Primeiro Mensageiro Único."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_06.py")
primeiro_unico = sol.primeiro_unico

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_06.py",
    limite_ccn=5,
    metodos=["primeiro_unico"],
    modo="fundamentos",
)

resultado("texto vazio", -1, primeiro_unico(""))
resultado("unico caractere", 0, primeiro_unico("a"))
resultado("todos iguais", -1, primeiro_unico("zzzz"))
resultado("primeiro no inicio", 0, primeiro_unico("leetcode"))
resultado("primeiro no meio", 2, primeiro_unico("loveleetcode"))
resultado("sem unico", -1, primeiro_unico("aabb"))
resultado("unico no fim", 6, primeiro_unico("aabbccz"))
resultado("caixa sensivel", 0, primeiro_unico("Aa"))
resultado("todos distintos", 0, primeiro_unico("abcdef"))
resultado("arara sem unico", -1, primeiro_unico("arara"))
resultado("unico apos varios pares", 4, primeiro_unico("aabbcdde"))
resultado("unicode com acento", 2, primeiro_unico("ééa"))
resultado("espacos e digitos", 3, primeiro_unico("0 0! "))

pequeno = "ab" * 1_000 + "z"
grande = "ab" * 10_000 + "z"
escala("n=2001", 2_001, lambda: primeiro_unico(pequeno))
escala("n=20001", 20_001, lambda: primeiro_unico(grande))

finalizar()
