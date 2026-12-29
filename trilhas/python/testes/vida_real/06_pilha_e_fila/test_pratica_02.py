"""Testes da Prática 02 — Normalizador de Caminhos Unix."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/06_pilha_e_fila/pratica_02.py")
normalizar_caminho_unix = sol.normalizar_caminho_unix

iniciar(
    arquivo_fonte="vida_real/06_pilha_e_fila/pratica_02.py",
    limite_ccn=6,
    metodos=["normalizar_caminho_unix"],
    modo="vida_real",
)

resultado("entrada vazia", "/", normalizar_caminho_unix(""))
resultado("apenas raiz", "/", normalizar_caminho_unix("/"))
resultado("barras duplas na raiz", "/", normalizar_caminho_unix("//"))
resultado("barras duplas no inicio com segmento", "/foo", normalizar_caminho_unix("//foo"))
resultado("subir alem da raiz", "/", normalizar_caminho_unix("/../"))
resultado("multiplos subir alem da raiz", "/etc/hosts", normalizar_caminho_unix("/../../../etc/hosts"))
resultado("ponto e dois pontos combinados", "/c", normalizar_caminho_unix("/a/./b/../../c/"))
resultado("barras repetidas no meio e fim", "/home/foo", normalizar_caminho_unix("/home//foo/"))
resultado("caminho relativo convertido para canonico", "/a/c", normalizar_caminho_unix("a/b/../c"))
resultado("nome com tres pontos preservado", "/a/.../b", normalizar_caminho_unix("/a/.../b"))
resultado("diretorio com ponto no nome", "/.config/app", normalizar_caminho_unix("/.config/./app/"))

rota_pequena = "/a/b/../c/./d" * 200
rota_grande = "/a/b/../c/./d" * 2_000
escala("n=2600", 2_600, lambda: normalizar_caminho_unix(rota_pequena))
escala("n=26000", 26_000, lambda: normalizar_caminho_unix(rota_grande))

finalizar()
