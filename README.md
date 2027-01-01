<div align="center">
  <p>
    <img src="https://raw.githubusercontent.com/diasgarcia/beremiz/main/assets/beremiz.png" alt="beremiz" height="54" align="absmiddle" />
    &nbsp;
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/diasgarcia/beremiz/main/assets/wordmark-dark.svg" />
      <source media="(prefers-color-scheme: light)" srcset="https://raw.githubusercontent.com/diasgarcia/beremiz/main/assets/wordmark-light.svg" />
      <img src="https://raw.githubusercontent.com/diasgarcia/beremiz/main/assets/wordmark-dark.svg" alt="beremiz" height="54" align="absmiddle" />
    </picture>
  </p>

  <p>
    <a href="#currículo-concluído"><img src="https://img.shields.io/badge/trilha-C%2B%2B20-00599C?style=flat-square&labelColor=242428" alt="trilha C++20" /></a>
    <a href="PROGRESSO.md"><img src="https://img.shields.io/badge/m%C3%B3dulos-11%2F11-2ea44f?style=flat-square&labelColor=242428" alt="módulos 11 de 11" /></a>
    <a href="#como-executar-localmente"><img src="https://img.shields.io/badge/exerc%C3%ADcios-148%20(1.624%20testes)-0078d4?style=flat-square&labelColor=242428" alt="148 exercícios e 1.624 testes" /></a>
    <a href="#currículo-concluído"><img src="https://img.shields.io/badge/bosses-46%20LeetCode-f5a623?style=flat-square&labelColor=242428" alt="46 bosses LeetCode" /></a>
    <a href="https://beremiz.diasgarcia.com/"><img src="https://img.shields.io/badge/docs-mdBook-8957e5?style=flat-square&labelColor=242428" alt="documentação mdBook" /></a>
  </p>

  <p>
    Exemplo completo de um workspace <b>C++20</b> gerado com o <b>beremiz</b>.<br />
    Todos os <b>11 módulos</b> do currículo resolvidos, compilados com <code>-Wall -Wextra</code> (0 warnings) e validados com guias de <b>Fundamentos</b> e <b>Vida Real</b>.
  </p>

  <p>
    <a href="https://beremiz.diasgarcia.com/">Documentação</a> ·
    <a href="https://github.com/diasgarcia/beremiz/tree/main">Branch main</a> ·
    <a href="https://github.com/diasgarcia/beremiz/tree/exemplo-py">Exemplo Python</a> ·
    <a href="PROGRESSO.md">Progresso</a> ·
    <a href="#estrutura-do-workspace">Estrutura</a> ·
    <a href="#currículo-concluído">Currículo</a> ·
    <a href="#como-executar-localmente">Como executar</a>
  </p>
</div>

<br />

> *"O problema parece um labirinto apenas até encontrarmos o fio lógico que o desfaz em peças simples."*

Esta branch (`exemplo-cpp`) serve como vitrine navegável de uma trilha completa em **C++20** do **[Beremiz](https://github.com/diasgarcia/beremiz)** — desde o primeiro laço em `std::vector` até algoritmos de grafos — com arquivos de solução limpos, suítes de testes separadas, análise determinística de CCN e lint pedagógico via `tree-sitter`.

## Resumo da trilha

| Indicador | Resultado |
| --- | --- |
| **Módulos concluídos** | `11 / 11` (currículo completo) |
| **Competências dominadas** | `79 / 79` |
| **Exercícios de fundamentos** | `115` soluções em `modo: "fundamentos"` (restrições pedagógicas AST) |
| **Práticas de Vida Real** | `33` cenários práticos em `modo: "vida_real"` (STL C++20 idiomática liberada) |
| **Bosses do LeetCode** | `46 / 46` resolvidos dentro da progressão dos módulos |
| **Guias de teoria** | `22` documentos (`11` de fundamentos + `11` de Vida Real) |
| **Validação (`beremiz run`)** | `1.624 / 1.624` testes passando · `0` warnings (`-Wall -Wextra`) · `100%` CCN OK `[ast]` · `0` violações AST |
| **Versão da plataforma** | `v0.4.3` |

## Estrutura do workspace

```text
.
├── .agents/skills/              # 14 skills padrão aberto (continuar, revisar, dica, proximo...)
├── .beremiz/
│   ├── agentes/                 # Papéis canônicos (beremiz, verificador, revisor, criador, guardiao-git)
│   ├── curriculo/               # Matriz de módulos, competências e Bosses
│   ├── linguagens/              # Language Packs oficiais (Tier 1)
│   ├── regras/                  # Pedagogia, dicas 1-5, CCN e disciplina Git
│   ├── estado.json              # Fonte da verdade estruturada da trilha
│   └── armadilhas.json          # Registro adaptativo de erros recorrentes
├── trilhas/cpp/
│   ├── teoria/                  # 11 guias de fundamentos (abertos com o enigma de cada módulo)
│   │   └── vida_real/           # 11 guias de STL C++20 e custos Big-O reais
│   ├── exercicios/              # 115 arquivos limpos de solução (enunciado + implementação)
│   ├── vida_real/               # 33 práticas de engenharia com STL moderna
│   ├── testes/                  # 148 suítes paralelas pareadas pelo beremiz-engine
│   └── include/beremiz_sdk.hpp  # SDK header-only NDJSON (BEREMIZ_EVENT) + escala anti-DCE
├── scripts/                     # Launchers multiplataforma (beremiz.ps1 / beremiz.sh)
├── AGENTS.md                    # Manual universal lido pelo agente de código
├── PROGRESSO.md                 # Visão humana sincronizada a partir de estado.json
└── opencode.json                # Adaptador fino conectando o agente principal e subagentes
```

- **[PROGRESSO.md](PROGRESSO.md):** resumo sincronizado automaticamente via `beremiz sync-progresso`.
- **[`.beremiz/estado.json`](.beremiz/estado.json):** histórico completo com competências, Bosses vencidos e versão da plataforma.
- **[`.beremiz/armadilhas.json`](.beremiz/armadilhas.json):** registro adaptativo de padrões de erro para reforço.

## Currículo concluído

| # | Módulo | Teoria | Vida Real | Fundamentos | Práticas | Bosses LeetCode |
| :-: | --- | --- | --- | :-: | :-: | --- |
| 01 | **Arrays e loops** | [Guia](trilhas/cpp/teoria/01_arrays_e_loops.md) | [STL](trilhas/cpp/teoria/vida_real/01_arrays_e_loops.md) | [15](trilhas/cpp/exercicios/01_arrays_e_loops/) | [3](trilhas/cpp/vida_real/01_arrays_e_loops/) | `#485`, `#724`, `#1480`, `#1672` |
| 02 | **Strings** | [Guia](trilhas/cpp/teoria/02_strings.md) | [STL](trilhas/cpp/teoria/vida_real/02_strings.md) | [13](trilhas/cpp/exercicios/02_strings/) | [3](trilhas/cpp/vida_real/02_strings/) | `#14`, `#28`, `#125`, `#344` |
| 03 | **HashMap e HashSet** | [Guia](trilhas/cpp/teoria/03_hashmap_e_hashset.md) | [STL](trilhas/cpp/teoria/vida_real/03_hashmap_e_hashset.md) | [12](trilhas/cpp/exercicios/03_hashmap_e_hashset/) | [3](trilhas/cpp/vida_real/03_hashmap_e_hashset/) | `#1`, `#49`, `#217`, `#242`, `#560` |
| 04 | **Dois ponteiros** | [Guia](trilhas/cpp/teoria/04_dois_ponteiros.md) | [STL](trilhas/cpp/teoria/vida_real/04_dois_ponteiros.md) | [10](trilhas/cpp/exercicios/04_dois_ponteiros/) | [3](trilhas/cpp/vida_real/04_dois_ponteiros/) | `#11`, `#15`, `#167`, `#283` |
| 05 | **Janela deslizante** | [Guia](trilhas/cpp/teoria/05_janela_deslizante.md) | [STL](trilhas/cpp/teoria/vida_real/05_janela_deslizante.md) | [9](trilhas/cpp/exercicios/05_janela_deslizante/) | [3](trilhas/cpp/vida_real/05_janela_deslizante/) | `#3`, `#121`, `#209`, `#424` |
| 06 | **Pilha e fila** | [Guia](trilhas/cpp/teoria/06_pilha_e_fila.md) | [STL](trilhas/cpp/teoria/vida_real/06_pilha_e_fila.md) | [10](trilhas/cpp/exercicios/06_pilha_e_fila/) | [3](trilhas/cpp/vida_real/06_pilha_e_fila/) | `#20`, `#150`, `#155`, `#739` |
| 07 | **Busca binária** | [Guia](trilhas/cpp/teoria/07_busca_binaria.md) | [STL](trilhas/cpp/teoria/vida_real/07_busca_binaria.md) | [10](trilhas/cpp/exercicios/07_busca_binaria/) | [3](trilhas/cpp/vida_real/07_busca_binaria/) | `#33`, `#34`, `#35`, `#704`, `#875` |
| 08 | **Recursão e backtracking** | [Guia](trilhas/cpp/teoria/08_recursao_e_backtracking.md) | [STL](trilhas/cpp/teoria/vida_real/08_recursao_e_backtracking.md) | [9](trilhas/cpp/exercicios/08_recursao_e_backtracking/) | [3](trilhas/cpp/vida_real/08_recursao_e_backtracking/) | `#39`, `#46`, `#78`, `#509` |
| 09 | **Lista encadeada** | [Guia](trilhas/cpp/teoria/09_lista_encadeada.md) | [STL](trilhas/cpp/teoria/vida_real/09_lista_encadeada.md) | [9](trilhas/cpp/exercicios/09_lista_encadeada/) | [3](trilhas/cpp/vida_real/09_lista_encadeada/) | `#19`, `#21`, `#141`, `#206` |
| 10 | **Árvores** | [Guia](trilhas/cpp/teoria/10_arvores.md) | [STL](trilhas/cpp/teoria/vida_real/10_arvores.md) | [9](trilhas/cpp/exercicios/10_arvores/) | [3](trilhas/cpp/vida_real/10_arvores/) | `#98`, `#102`, `#104`, `#226` |
| 11 | **Grafos** | [Guia](trilhas/cpp/teoria/11_grafos.md) | [STL](trilhas/cpp/teoria/vida_real/11_grafos.md) | [9](trilhas/cpp/exercicios/11_grafos/) | [3](trilhas/cpp/vida_real/11_grafos/) | `#133`, `#200`, `#207`, `#994` |

## Como executar localmente

Você precisa apenas de um compilador **`g++`** com suporte a **C++20** instalado.

```bash
git clone --branch exemplo-cpp --single-branch https://github.com/diasgarcia/beremiz.git exemplo-cpp
cd exemplo-cpp
```

### Com a CLI global (recomendado)

```bash
npm install -g @diasgarcia/beremiz

# Valida o exercício ativo no estado.json
beremiz run

# Valida qualquer exercício de fundamentos ou prática de Vida Real
beremiz run trilhas/cpp/exercicios/03_hashmap_e_hashset/exercicio_08.cpp
beremiz run trilhas/cpp/vida_real/11_grafos/pratica_03.cpp

# Verifica a consistência entre estado.json e disco
beremiz status
```

### Sem Node.js (via launchers locais)

```powershell
# Windows (PowerShell)
.\scripts\beremiz.ps1 run
.\scripts\beremiz.ps1 run trilhas/cpp/exercicios/07_busca_binaria/exercicio_10.cpp
```

```bash
# Linux / macOS
./scripts/beremiz.sh run
./scripts/beremiz.sh run trilhas/cpp/exercicios/07_busca_binaria/exercicio_10.cpp
```

## Comece sua própria trilha

Para criar um workspace limpo do zero na sua linguagem preferida (`python`, `cpp`, `java`, `typescript`, `javascript` ou qualquer outra instalada no PC):

```bash
npx @diasgarcia/beremiz@latest new meus-estudos
cd meus-estudos
```

Abra a pasta no seu editor, inicie seu agente de código (OpenCode, Antigravity, Claude Code, Codex ou Cursor) e diga **"oi"** ou acione a skill **`continuar`**.

- Documentação completa: **[beremiz.diasgarcia.com](https://beremiz.diasgarcia.com/)**
- Código da plataforma e motor Rust: **[branch `main`](https://github.com/diasgarcia/beremiz/tree/main)**
