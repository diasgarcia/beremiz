"""Testes do Exercício 05 — O Trecho Procurado."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/02_strings/exercicio_05.py")
buscar_e_extrair = sol.buscar_e_extrair

iniciar(
    arquivo_fonte="exercicios/02_strings/exercicio_05.py",
    limite_ccn=7,
    metodos=["buscar_e_extrair"],
    modo="fundamentos",
)

resultado("ocorrencia no meio", (2, "rav"), buscar_e_extrair("Caravana", "rav"))
resultado("ocorrencia no inicio", (0, "Car"), buscar_e_extrair("Caravana", "Car"))
resultado("ocorrencia no fim", (5, "ana"), buscar_e_extrair("Caravana", "ana"))
resultado("sem ocorrencia", (-1, ""), buscar_e_extrair("Caravana", "xyz"))
resultado("abracadabra cad", (4, "cad"), buscar_e_extrair("abracadabra", "cad"))
resultado("repetidos aaa em aaaaa", (0, "aaa"), buscar_e_extrair("aaaaa", "aaa"))
resultado("alvo maior que texto", (-1, ""), buscar_e_extrair("abc", "abcd"))
resultado("um caractere no fim", (2, "c"), buscar_e_extrair("abc", "c"))
resultado("um caractere ausente", (-1, ""), buscar_e_extrair("abc", "z"))
resultado("caixa sensivel sem match", (-1, ""), buscar_e_extrair("ABC", "bc"))
resultado("caixa sensivel com match", (1, "BC"), buscar_e_extrair("ABC", "BC"))
resultado(
    "sobreposicao aba em abababa", (0, "aba"), buscar_e_extrair("abababa", "aba")
)
resultado("primeiro de varios na em banana", (2, "na"), buscar_e_extrair("banana", "na"))
resultado("texto vazio", (-1, ""), buscar_e_extrair("", "a"))
resultado("alvo igual ao texto", (0, "exato"), buscar_e_extrair("exato", "exato"))
resultado("todos iguais zzz em zzzz", (0, "zzz"), buscar_e_extrair("zzzz", "zzz"))
resultado("espacos e simbolos", (2, "b-c"), buscar_e_extrair("a b-c d", "b-c"))
resultado("cem caracteres", (2, "cab"), buscar_e_extrair("abc" * 33 + "z", "cab"))
resultado(
    "ocorrencia no fim de texto longo",
    (100, "abc"),
    buscar_e_extrair("x" * 100 + "abc", "abc"),
)
resultado("primeiro c em abcabc", (2, "c"), buscar_e_extrair("abcabc", "c"))

pequeno = "ab" * 1_000
grande = "ab" * 10_000
escala("n=2000", 2_000, lambda: buscar_e_extrair(pequeno, "zz"))
escala("n=20000", 20_000, lambda: buscar_e_extrair(grande, "zz"))

finalizar()
