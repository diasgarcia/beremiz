# Exemplo real (`exemplo-py`)

Antes de iniciar sua própria trilha, você pode navegar por um workspace completo do Beremiz na branch pública **[`exemplo-py`](https://github.com/diasgarcia/beremiz/tree/exemplo-py)** no GitHub.

<div class="beremiz-stats">
  <div class="beremiz-stat"><strong>11 / 11</strong><span>Módulos concluídos</span></div>
  <div class="beremiz-stat"><strong>79 / 79</strong><span>Competências</span></div>
  <div class="beremiz-stat"><strong>115</strong><span>Fundamentos</span></div>
  <div class="beremiz-stat"><strong>33</strong><span>Práticas Vida Real</span></div>
  <div class="beremiz-stat"><strong>46</strong><span>Bosses LeetCode</span></div>
  <div class="beremiz-stat"><strong>1.874</strong><span>Testes passando</span></div>
</div>

## O que existe na branch `exemplo-py`

- **22 guias de teoria:** 11 guias de fundamentos em `trilhas/python/teoria/` (cada um abrindo com o enigma do módulo) e 11 guias idiomáticos de biblioteca padrão em `trilhas/python/teoria/vida_real/`.
- **115 soluções de fundamentos:** arquivos limpos contendo apenas enunciado, restrições e implementação, todos com `0` violações de lint AST e `100%` CCN `OK [ast]`.
- **33 práticas de Vida Real:** cenários de engenharia usando a biblioteca padrão do Python (`Counter`, `deque`, `bisect`, `heapq`, `graphlib`, `itertools`...) em `modo: "vida_real"`.
- **148 suítes de testes separadas:** todas em `trilhas/python/testes/` usando o SDK `beremiz_sdk.py` com medições de escala por mediana de 3 execuções.
- **Estado sincronizado:** `.beremiz/estado.json`, `.beremiz/armadilhas.json` e `PROGRESSO.md` refletindo a trilha completa.

## Como clonar e validar na sua máquina

Você precisa apenas de **Python 3.11+**. Clone somente a branch de exemplo:

```bash
git clone --branch exemplo-py --single-branch https://github.com/diasgarcia/beremiz.git exemplo-py
cd exemplo-py
```

Execute qualquer exercício de fundamentos ou prática de Vida Real:

```bash
# Com a CLI global
beremiz status
beremiz run trilhas/python/exercicios/03_hashmap_e_hashset/exercicio_08.py
beremiz run trilhas/python/vida_real/11_grafos/pratica_01.py

# Ou sem Node.js, via launchers locais
.\scripts\beremiz.ps1 run trilhas/python/exercicios/07_busca_binaria/exercicio_10.py  # Windows
./scripts/beremiz.sh run trilhas/python/exercicios/07_busca_binaria/exercicio_10.py   # Linux / macOS
```

<div class="beremiz-callout beremiz-callout-ok">
  <strong>Dica de estudo</strong>
  <p>Use a branch <code>exemplo-py</code> para entender o formato dos arquivos, dos testes separados e dos guias de teoria. Quando for estudar para valer, crie seu próprio workspace limpo com <code>npx @diasgarcia/beremiz@latest new meus-estudos</code>.</p>
</div>
