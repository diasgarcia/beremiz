"""Testes do Exercício 09 — A Cifra dos Dois Escribas."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/03_hashmap_e_hashset/exercicio_09.py")
sao_isomorficas = sol.sao_isomorficas

iniciar(
    arquivo_fonte="exercicios/03_hashmap_e_hashset/exercicio_09.py",
    limite_ccn=9,
    metodos=["sao_isomorficas"],
    modo="fundamentos",
)

resultado("ambas vazias", True, sao_isomorficas("", ""))
resultado("tamanhos diferentes", False, sao_isomorficas("ab", "abc"))
resultado("uma vazia", False, sao_isomorficas("", "a"))
resultado("unico igual", True, sao_isomorficas("a", "a"))
resultado("unico diferente", True, sao_isomorficas("a", "z"))
resultado("egg add", True, sao_isomorficas("egg", "add"))
resultado("foo bar", False, sao_isomorficas("foo", "bar"))
resultado("paper title", True, sao_isomorficas("paper", "title"))
resultado("colisao dois para um ab aa", False, sao_isomorficas("ab", "aa"))
resultado("colisao um para dois aa ab", False, sao_isomorficas("aa", "ab"))
resultado("colisao tardia badc baba", False, sao_isomorficas("badc", "baba"))
resultado("todos iguais", True, sao_isomorficas("aaaa", "zzzz"))
resultado("caixa sensivel", True, sao_isomorficas("AaBb", "XxYy"))
resultado("caixa sensivel falha", False, sao_isomorficas("Aa", "xx"))
resultado("unicode bijeccao", True, sao_isomorficas("café", "1234"))
resultado("troca mutua ab ba", True, sao_isomorficas("abba", "baab"))

peq_a = "abcd" * 500
peq_b = "wxyz" * 500
grd_a = "abcd" * 5_000
grd_b = "wxyz" * 5_000
escala("n=2000", 2_000, lambda: sao_isomorficas(peq_a, peq_b))
escala("n=20000", 20_000, lambda: sao_isomorficas(grd_a, grd_b))

finalizar()
