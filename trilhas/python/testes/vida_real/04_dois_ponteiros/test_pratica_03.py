"""Testes da Prática 03 — Emparelhamento de Ofertas no Order Book."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/04_dois_ponteiros/pratica_03.py")
emparelhar_ofertas_orcamento = sol.emparelhar_ofertas_orcamento

iniciar(
    arquivo_fonte="vida_real/04_dois_ponteiros/pratica_03.py",
    limite_ccn=8,
    metodos=["emparelhar_ofertas_orcamento"],
    modo="vida_real",
)

resultado("ambas vazias", None, emparelhar_ofertas_orcamento([], [], 50))
resultado("compras vazia", None, emparelhar_ofertas_orcamento([], [10, 20], 50))
resultado("vendas vazia", None, emparelhar_ofertas_orcamento([10, 20], [], 50))
resultado("nenhum par cabe no orcamento", None, emparelhar_ofertas_orcamento([50, 60], [50, 60], 80))
resultado("soma exata ao orcamento", (20, 25), emparelhar_ofertas_orcamento([10, 20, 30], [5, 15, 25], 45))
resultado("empate escolhe menor compra", (10, 25), emparelhar_ofertas_orcamento([10, 20, 30], [5, 15, 25], 40))
resultado("um elemento cada cabe", (7, 8), emparelhar_ofertas_orcamento([7], [8], 15))
resultado("um elemento cada estoura", None, emparelhar_ofertas_orcamento([7], [9], 15))
resultado("duplicados nas listas", (10, 10), emparelhar_ofertas_orcamento([10, 10, 20], [10, 10, 30], 25))
resultado("valores negativos", (-10, -2), emparelhar_ofertas_orcamento([-20, -10, -5], [-8, -2, 10], -12))
resultado("melhor par usa extremidades", (1, 99), emparelhar_ofertas_orcamento([1, 50, 80], [2, 40, 99], 100))

orig_c = [10, 20, 30]
orig_v = [5, 15, 25]
resultado("preserva entradas retorno", (20, 25), emparelhar_ofertas_orcamento(orig_c, orig_v, 45))
resultado("compras inalterada", [10, 20, 30], orig_c)
resultado("vendas inalterada", [5, 15, 25], orig_v)

c_peq = list(range(0, 2_000, 2))
v_peq = list(range(1, 2_000, 2))
c_grd = list(range(0, 20_000, 2))
v_grd = list(range(1, 20_000, 2))
escala("n=2000", 2_000, lambda: emparelhar_ofertas_orcamento(c_peq, v_peq, 1_999))
escala("n=20000", 20_000, lambda: emparelhar_ofertas_orcamento(c_grd, v_grd, 19_999))

finalizar()
