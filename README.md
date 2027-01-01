<div align="center">
  <p>
    <img src="assets/beremiz.png" alt="beremiz" height="54" align="absmiddle" />
    &nbsp;
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="assets/wordmark-dark.svg" />
      <source media="(prefers-color-scheme: light)" srcset="assets/wordmark-light.svg" />
      <img src="assets/wordmark-dark.svg" alt="beremiz" height="54" align="absmiddle" />
    </picture>
  </p>

  <p>
    <a href="https://beremiz.diasgarcia.com/"><img src="https://img.shields.io/badge/docs-mdBook-f5a623?style=flat-square&labelColor=242428" alt="documentação mdBook" /></a>
    <a href="https://www.npmjs.com/package/@diasgarcia/beremiz"><img src="https://img.shields.io/badge/npm-%40diasgarcia%2Fberemiz-cb3837?style=flat-square&labelColor=242428" alt="npm @diasgarcia/beremiz" /></a>
    <a href="LICENSE"><img src="https://img.shields.io/badge/license-AGPL--3.0-8957e5?style=flat-square&labelColor=242428" alt="licença AGPL-3.0" /></a>
    <a href="engine/Cargo.toml"><img src="https://img.shields.io/badge/rust-engine-ce422b?style=flat-square&labelColor=242428" alt="motor Rust" /></a>
    <a href="#início-rápido"><img src="https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-0078d4?style=flat-square&labelColor=242428" alt="plataforma Windows | Linux | macOS" /></a>
  </p>

  <p>
    Mentoria progressiva de algoritmos e estruturas de dados guiada por agentes de IA.<br />
    Agnóstica de linguagem, desmontando cada conceito até problemas reais do <b>LeetCode</b>.
  </p>

  <p>
    <a href="https://beremiz.diasgarcia.com/">Documentação</a> ·
    <a href="#início-rápido">Início rápido</a> ·
    <a href="https://github.com/diasgarcia/beremiz/tree/exemplo-py">Exemplo Python</a> ·
    <a href="https://github.com/diasgarcia/beremiz/tree/exemplo-cpp">Exemplo C++20</a> ·
    <a href="#linguagens-suportadas">Linguagens</a> ·
    <a href="#roadmap-de-módulos">Currículo</a> ·
    <a href="#skills-disponíveis">Skills</a>
  </p>
</div>

<br />

> *"O problema parece um labirinto apenas até encontrarmos o fio lógico que o desfaz em peças simples."*

Inspirado em *O Homem que Calculava* (Malba Tahan), o **beremiz** transforma o estudo de algoritmos em uma jornada estruturada dentro do seu próprio editor (VS Code, Cursor, Neovim) com qualquer agente compatível com `AGENTS.md` e `.agents/skills/` (OpenCode, Antigravity, Claude Code, Codex).

## Início rápido

Você precisa ter instalada **apenas a linguagem que quer estudar** (por exemplo, só Python, só Node ou só Java). Não é necessário instalar Rust nem as outras linguagens.

### Via npm / npx (recomendado — workspace limpo sem `engine/`)

```bash
npx @diasgarcia/beremiz@latest new meus-estudos
# ou informe o agente diretamente (opencode, claude, cursor, copilot, padrao, todos):
npx @diasgarcia/beremiz@latest new meus-estudos --agent opencode
cd meus-estudos
```

Se quiser usar `beremiz run`, `beremiz status` e `beremiz update` direto no terminal (em vez de `.\scripts\beremiz.ps1` / `./scripts/beremiz.sh`), instale globalmente uma vez:

```bash
npm install -g @diasgarcia/beremiz
beremiz run
```

> Em terminal interativo, `beremiz new` pergunta qual agente você vai usar e cria apenas o adaptador fino correspondente (ex.: `opencode.json` apontando para `.beremiz/agentes/`). Para adicionar/trocar depois em qualquer workspace (inclusive em Fork/Clone), rode `beremiz setup-agent <agente>`.

### Via Fork / Clone no GitHub (também funciona sem Node.js)

```bash
git clone https://github.com/diasgarcia/beremiz.git
cd beremiz
```

> Com Rust instalado, os launchers (`scripts/beremiz.ps1` e `scripts/beremiz.sh`) compilam `engine/` automaticamente na primeira execução. Sem Rust, baixam o binário pré-compilado oficial da Release validando SHA-256.

### Primeiros passos no editor

1. Abra a pasta criada no seu editor preferido.
2. Abra seu agente de código (OpenCode, Antigravity, Claude Code, Codex ou Cursor).
3. Diga **"oi"** ou acione a skill **`continuar`**.
4. O **Beremiz** pergunta a linguagem desejada, valida o ambiente com `doctor`, cria `trilhas/<linguagem>/` e gera a teoria + primeiro exercício.

## Como funciona

- **Competências sem número fixo:** cada módulo define uma matriz de micro-habilidades e casos extremos obrigatórios — gera 5 ou 30+ exercícios, o que o domínio real exigir.
- **Arquivo de solução limpo + testes separados:** você edita apenas enunciado e função em `trilhas/<lang>/exercicios/` (ou `src/main/java/`), enquanto os testes rodam a partir da pasta paralela `testes/` (`src/test/java/`), sem ruído nem falsos positivos de lint.
- **Reforço adaptativo:** erros recorrentes são registrados em `.beremiz/armadilhas.json` para direcionar novos exercícios antes de avançar.
- **Bosses reais do LeetCode:** cada problema clássico só é liberado quando 100% das competências que o compõem estão dominadas.
- **Etapa opcional Vida Real:** ao concluir um módulo, o Beremiz oferece uma prática opcional em `trilhas/<lang>/vida_real/` liberando métodos prontos e idiomáticos da biblioteca padrão (`modo: "vida_real"`).
- **Motor determinístico em Rust (`beremiz-engine`):** executa testes via protocolo universal `BEREMIZ_EVENT`, calcula CCN (`tree-sitter` em 10 gramáticas + fallback léxico universal), aplica lint pedagógico via AST e observa velocidade/escala Big-O com *warm-up* + mediana de 3 de forma **não bloqueante**.

> Quer ver como fica um workspace completo? Confira as branches **[`exemplo-py`](https://github.com/diasgarcia/beremiz/tree/exemplo-py)** (Python 3.11+, `1.874` testes) e **[`exemplo-cpp`](https://github.com/diasgarcia/beremiz/tree/exemplo-cpp)** (C++20 `-Wall -Wextra`, `1.624` testes) — ambas com os **11 módulos**, **115 exercícios de fundamentos**, **33 práticas de Vida Real**, **46 Bosses LeetCode**, **22 guias de teoria** (`teoria/` e `teoria/vida_real/`), testes separados e `PROGRESSO.md` sincronizado.

## Linguagens suportadas

### Tier 1 — Packs oficiais (Top 5 LeetCode)

| Linguagem | ID | Validação e execução | Análise CCN |
| --- | --- | --- | --- |
| **Python** | `python` | `py_compile` + `python` (3.11+) | AST (`tree-sitter`) |
| **C++** | `cpp` | `g++ -std=c++20 -Wall -Wextra` | AST (`tree-sitter`) |
| **Java** | `java` | `javac` + `java` (JDK 17+) | AST (`tree-sitter`) |
| **TypeScript** | `typescript` | `node` (Node 22+ nativo) | AST (`tree-sitter`) |
| **JavaScript** | `javascript` | `node --check` + `node` (ESM) | AST (`tree-sitter`) |

### Tier 2 — Modo universal (qualquer linguagem)

Quer estudar em **Go, Rust, C#, Ruby, Lua, Zig, Elixir ou AWK**? Basta informar a linguagem no onboarding. O Beremiz valida o runtime local, gera um pack sob medida em `.beremiz/linguagens-locais/<id>/` conectado ao protocolo `BEREMIZ_EVENT` e mede CCN via `tree-sitter` (quando embutido) ou via analisador léxico configurável (`heuristico`).

## Roadmap de módulos

| Módulo | Tema | Exemplos de Bosses (LeetCode) |
| --- | --- | --- |
| 01 | Arrays e loops | #1480 Running Sum, #1672 Richest Customer Wealth, #485 Max Consecutive Ones, #724 Find Pivot Index |
| 02 | Strings | #344 Reverse String, #14 Longest Common Prefix, #125 Valid Palindrome, #28 First Occurrence |
| 03 | HashMap e HashSet | #217 Contains Duplicate, #242 Valid Anagram, #1 Two Sum, #49 Group Anagrams, #560 Subarray Sum |
| 04 | Dois ponteiros | #283 Move Zeroes, #167 Two Sum II, #11 Container With Most Water, #15 3Sum |
| 05 | Janela deslizante | #121 Best Time to Buy/Sell Stock, #209 Min Size Subarray, #3 Longest Substring, #424 Repeating Char |
| 06 | Pilha e fila | #20 Valid Parentheses, #155 Min Stack, #150 Evaluate RPN, #739 Daily Temperatures |
| 07 | Busca binária | #704 Binary Search, #35 Search Insert, #34 First/Last Position, #33 Rotated Array, #875 Koko |
| 08 | Recursão e backtracking | #509 Fibonacci, #78 Subsets, #46 Permutations, #39 Combination Sum |
| 09 | Lista encadeada | #206 Reverse List, #21 Merge Two Lists, #141 Linked List Cycle, #19 Remove Nth From End |
| 10 | Árvores | #104 Max Depth, #226 Invert Tree, #102 Level Order, #98 Validate BST |
| 11 | Grafos | #200 Number of Islands, #133 Clone Graph, #994 Rotting Oranges, #207 Course Schedule |

## Skills disponíveis

Todos os fluxos seguem o padrão aberto `.agents/skills/` (sem duplicação proprietária):

| Skill | Ação |
| --- | --- |
| `continuar` | Conduz o onboarding ou aponta o próximo passo exato da trilha |
| `validar` | Executa compilação/tipos, testes, CCN e lint pedagógico (100% objetivo) |
| `revisar` | Valida, revisa código/clean code/complexidade e pergunta se você quer refinar ou avançar |
| `dica` | Entrega uma dica progressiva (níveis 1 a 5) sem spoiler prematuro |
| `proximo` | Cria exatamente um próximo exercício se o atual estiver aprovado |
| `analisar` | Detalha CCN, restrições AST e observação empírica de escala Big-O |
| `progresso` | Exibe competências dominadas, Bosses vencidos e consistência com o disco |
| `simular` | Conduz prova de mesa passo a passo em uma entrada pequena |
| `vida-real` | Ativa a prática opcional pós-módulo liberando métodos prontos da stdlib |
| `quiz-do-modulo` | Aplica quiz conceitual (uma pergunta por vez) sobre o módulo |
| `retrospectiva-do-modulo` | Gera balanço baseado em evidências de um módulo concluído |
| `leetcode` | Conecta competências dominadas a problemas reais do LeetCode por dificuldade |
| `poliglota` | Abre uma nova linguagem ou revisita Bosses em outro idioma em `trilhas/` |
| `commit` | Valida branch `trilha/<lang>/modulo-NN-slug` e cria commit via `guardiao-git` |

## Documentação

A documentação completa está publicada em **[beremiz.diasgarcia.com](https://beremiz.diasgarcia.com/)**:

- [Introdução](https://beremiz.diasgarcia.com/) — visão geral, filosofia pedagógica e regra de ouro.
- [Instalação](https://beremiz.diasgarcia.com/primeiros-passos/instalacao) e [Início rápido](https://beremiz.diasgarcia.com/primeiros-passos/inicio-rapido) — `npx @diasgarcia/beremiz@latest`, CLI global, Fork/Clone e onboarding.
- [Exemplos reais (`exemplo-py` e `exemplo-cpp`)](https://beremiz.diasgarcia.com/primeiros-passos/exemplo-real) — vitrines completas dos 11 módulos em Python e C++20.
- [Ciclo de estudo](https://beremiz.diasgarcia.com/guias/ciclo-de-estudo) e [Skills e dicas](https://beremiz.diasgarcia.com/guias/skills-e-dicas) — fluxo `validar` → `revisar` → `proximo`, 14 skills e dicas 1–5.
- [Currículo e Bosses](https://beremiz.diasgarcia.com/guias/curriculo-e-bosses) e [Vida Real e poliglota](https://beremiz.diasgarcia.com/guias/vida-real-e-poliglota) — competências, reforço adaptativo e prática idiomática.
- [Agentes e adaptadores](https://beremiz.diasgarcia.com/configuracao/agentes-e-adaptadores), [Language Packs](https://beremiz.diasgarcia.com/configuracao/language-packs) e [Workspace e Git](https://beremiz.diasgarcia.com/configuracao/workspace-e-git).
- [Comandos da CLI](https://beremiz.diasgarcia.com/referencia/cli) e [Motor Rust e protocolo NDJSON](https://beremiz.diasgarcia.com/referencia/motor-e-protocolo) — referência completa dos 10 subcomandos, CCN, lint AST e escala Big-O.

## Licença

Distribuído sob a licença **GNU Affero General Public License v3.0 (AGPL-3.0)**. Veja [LICENSE](LICENSE).
