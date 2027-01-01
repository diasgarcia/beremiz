# Exemplos reais (`exemplo-py` e `exemplo-cpp`)

Antes de iniciar sua própria trilha, você pode navegar por dois workspaces completos do Beremiz publicados em branches dedicadas no GitHub — cobrindo os **11 módulos** do currículo de ponta a ponta em **Python** e em **C++20**.

<div class="beremiz-stats">
  <div class="beremiz-stat"><strong>2</strong><span>Trilhas completas</span></div>
  <div class="beremiz-stat"><strong>11 / 11</strong><span>Módulos por trilha</span></div>
  <div class="beremiz-stat"><strong>79 / 79</strong><span>Competências</span></div>
  <div class="beremiz-stat"><strong>148</strong><span>Exercícios + Vida Real</span></div>
  <div class="beremiz-stat"><strong>46</strong><span>Bosses LeetCode</span></div>
  <div class="beremiz-stat"><strong>22</strong><span>Guias de teoria</span></div>
</div>

## Vitrines disponíveis

| Branch | Linguagem | Requisitos | Soluções e testes | Qualidade validada (`beremiz run`) |
| --- | --- | --- | --- | --- |
| **[`exemplo-py`](https://github.com/diasgarcia/beremiz/tree/exemplo-py)** | Python 3.11+ | `python` | `115` fundamentos + `33` Vida Real (`148` suítes) | `1.874 / 1.874` testes · `100%` CCN OK `[ast]` · `0` violações AST |
| **[`exemplo-cpp`](https://github.com/diasgarcia/beremiz/tree/exemplo-cpp)** | C++20 | `g++` (C++20) | `115` fundamentos + `33` Vida Real (`148` suítes) | `1.624 / 1.624` testes · `0` warnings (`-Wall -Wextra`) · `100%` CCN OK `[ast]` · `0` violações AST |

## O que existe em cada branch de exemplo

- **22 guias de teoria:** 11 guias de fundamentos em `trilhas/<lang>/teoria/` (cada um abrindo com o enigma do módulo) e 11 guias idiomáticos de biblioteca padrão/STL em `trilhas/<lang>/teoria/vida_real/`.
- **115 soluções de fundamentos:** arquivos limpos contendo apenas enunciado, restrições e implementação, sem ruído de código de teste.
- **33 práticas de Vida Real:** cenários práticos de engenharia usando a biblioteca padrão da linguagem (`Counter`, `deque`, `bisect`, `heapq` em Python; `<algorithm>`, `<numeric>`, `<ranges>`, `std::string_view`, `std::list::splice` em C++20) em `modo: "vida_real"`.
- **148 suítes de testes separadas:** todas em `trilhas/<lang>/testes/` usando o SDK oficial (`beremiz_sdk.py` ou `beremiz_sdk.hpp`) com medições de escala por mediana de 3 execuções e proteção anti-DCE.
- **Estado sincronizado:** `.beremiz/estado.json`, `.beremiz/armadilhas.json` e `PROGRESSO.md` refletindo a trilha concluída.

## Como clonar e validar na sua máquina

### Python (`exemplo-py`)

```bash
git clone --branch exemplo-py --single-branch https://github.com/diasgarcia/beremiz.git exemplo-py
cd exemplo-py

beremiz status
beremiz run trilhas/python/exercicios/03_hashmap_e_hashset/exercicio_08.py
beremiz run trilhas/python/vida_real/11_grafos/pratica_01.py
```

### C++20 (`exemplo-cpp`)

```bash
git clone --branch exemplo-cpp --single-branch https://github.com/diasgarcia/beremiz.git exemplo-cpp
cd exemplo-cpp

beremiz status
beremiz run trilhas/cpp/exercicios/03_hashmap_e_hashset/exercicio_08.cpp
beremiz run trilhas/cpp/vida_real/11_grafos/pratica_03.cpp
```

*(Sem a CLI global, substitua `beremiz` por `.\scripts\beremiz.ps1` no Windows ou `./scripts/beremiz.sh` no Linux/macOS.)*

<div class="beremiz-callout beremiz-callout-ok">
  <strong>Dica de estudo</strong>
  <p>Use as branches <code>exemplo-py</code> e <code>exemplo-cpp</code> para conhecer o formato dos arquivos, dos testes separados e dos guias de teoria. Quando for estudar para valer, crie seu próprio workspace limpo com <code>npx @diasgarcia/beremiz@latest new meus-estudos</code>.</p>
</div>
