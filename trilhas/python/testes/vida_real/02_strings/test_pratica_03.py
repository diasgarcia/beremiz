"""Testes da Prática 03 — Mascaramento de Dados Sensíveis em Logs."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/02_strings/pratica_03.py")
mascarar_dados_sensiveis = sol.mascarar_dados_sensiveis

iniciar(
    arquivo_fonte="vida_real/02_strings/pratica_03.py",
    limite_ccn=4,
    metodos=["mascarar_dados_sensiveis"],
    modo="vida_real",
)

resultado("texto vazio", "", mascarar_dados_sensiveis(""))
resultado("apenas espacos", "   ", mascarar_dados_sensiveis("   "))
resultado(
    "sem dados sensiveis",
    "Pedido 9842 processado na versao 2.4.1",
    mascarar_dados_sensiveis("Pedido 9842 processado na versao 2.4.1"),
)
resultado(
    "email comum",
    "Usuario a***@empresa.com autenticou",
    mascarar_dados_sensiveis("Usuario ana.silva@empresa.com autenticou"),
)
resultado(
    "email com local de um caractere",
    "Contato x***@dom.io ok",
    mascarar_dados_sensiveis("Contato x@dom.io ok"),
)
resultado(
    "email com subdominio e plus",
    "Envio para d***@mail.org.br concluido",
    mascarar_dados_sensiveis("Envio para dev+alerta@mail.org.br concluido"),
)
resultado(
    "cpf formatado",
    "Titular CPF ***.***.***-01 validado",
    mascarar_dados_sensiveis("Titular CPF 123.456.789-01 validado"),
)
resultado(
    "cartao com espacos",
    "Cartao **** **** **** 4444 aprovado",
    mascarar_dados_sensiveis("Cartao 4111 2222 3333 4444 aprovado"),
)
resultado(
    "cartao com hifens",
    "Cartao ****-****-****-9876 recusado",
    mascarar_dados_sensiveis("Cartao 5500-1111-2222-9876 recusado"),
)
resultado(
    "multiplos dados na mesma linha",
    "user=r***@loja.com cpf=***.***.***-99 card=****-****-****-0004",
    mascarar_dados_sensiveis(
        "user=rafael@loja.com cpf=987.654.321-99 card=1234-5678-9012-0004"
    ),
)
resultado(
    "dois emails na mesma linha",
    "de a***@a.com para b***@b.com",
    mascarar_dados_sensiveis("de alice@a.com para bruno@b.com"),
)
resultado(
    "padroes invalidos preservados",
    "arroba @solta e numero 12.34.56-7 e cartao 1234-5678 9012-3456",
    mascarar_dados_sensiveis(
        "arroba @solta e numero 12.34.56-7 e cartao 1234-5678 9012-3456"
    ),
)

pequeno = "user=ana@empresa.com cpf=123.456.789-01 card=4111-2222-3333-4444\n" * 100
grande = "user=ana@empresa.com cpf=123.456.789-01 card=4111-2222-3333-4444\n" * 1_000
escala("n=6500", 6_500, lambda: mascarar_dados_sensiveis(pequeno))
escala("n=65000", 65_000, lambda: mascarar_dados_sensiveis(grande))

finalizar()
