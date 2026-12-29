"""Testes da Prática 01 — Consulta em Tabela de Faixas de Imposto."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/07_busca_binaria/pratica_01.py")
consultar_aliquota_faixa = sol.consultar_aliquota_faixa

iniciar(
    arquivo_fonte="vida_real/07_busca_binaria/pratica_01.py",
    limite_ccn=5,
    metodos=["consultar_aliquota_faixa"],
    modo="vida_real",
)

limites_padrao = [1000, 2500, 5000]
aliquotas_padrao = [0, 10, 20, 30]

resultado("tabela vazia", 0, consultar_aliquota_faixa(500, [], []))
resultado("faixa unica sem limites", 15, consultar_aliquota_faixa(999, [], [15]))
resultado("abaixo da primeira faixa", 0, consultar_aliquota_faixa(500, limites_padrao, aliquotas_padrao))
resultado("exatamente no primeiro corte", 10, consultar_aliquota_faixa(1000, limites_padrao, aliquotas_padrao))
resultado("um abaixo do segundo corte", 10, consultar_aliquota_faixa(2499, limites_padrao, aliquotas_padrao))
resultado("exatamente no segundo corte", 20, consultar_aliquota_faixa(2500, limites_padrao, aliquotas_padrao))
resultado("exatamente no ultimo corte", 30, consultar_aliquota_faixa(5000, limites_padrao, aliquotas_padrao))
resultado("muito acima do ultimo corte", 30, consultar_aliquota_faixa(10**9, limites_padrao, aliquotas_padrao))
resultado("valor negativo cai na primeira faixa", 0, consultar_aliquota_faixa(-50, limites_padrao, aliquotas_padrao))
resultado("dois cortes negativos e positivos", 5, consultar_aliquota_faixa(0, [-100, 100], [0, 5, 10]))

lim_pequenos = [i * 100 for i in range(2_000)]
aliq_pequenas = list(range(2_001))
lim_grandes = [i * 100 for i in range(20_000)]
aliq_grandes = list(range(20_001))
escala("n=2000", 2_000, lambda: consultar_aliquota_faixa(150_000, lim_pequenos, aliq_pequenas))
escala("n=20000", 20_000, lambda: consultar_aliquota_faixa(1_500_000, lim_grandes, aliq_grandes))

finalizar()
