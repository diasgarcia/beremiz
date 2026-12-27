# Beremiz

> *"O problema parece um labirinto apenas até encontrarmos o fio lógico que o desfaz em peças simples."*

**Beremiz** é uma plataforma de mentoria progressiva de algoritmos e estruturas de dados — guiada por agentes de IA — inspirada em *O Homem que Calculava* (Malba Tahan).

Em vez de decorar soluções de LeetCode ou ficar preso a uma única linguagem, o Beremiz:
1. **Pergunta qual linguagem você quer usar** logo na primeira conversa (suporte oficial Top 5 LeetCode + modo universal para qualquer linguagem instalada no seu PC).
2. **Desmonta cada conceito em competências e casos extremos reais** — quantos exercícios forem necessários (5 ou 30+), com reforço adaptativo sobre os seus próprios erros.
3. **Constrói o caminho até problemas reais do LeetCode ("Bosses")** que combinam exatamente as peças que você acabou de dominar.
4. **Oferece uma etapa opcional de Vida Real** ao final de cada módulo, liberando métodos prontos e idiomáticos da biblioteca padrão da sua linguagem em cenários práticos de engenharia.

---

## Como começar (zero fricção)

Você **só precisa ter instalada a linguagem que quer estudar** (por exemplo, apenas Python, ou apenas Node, ou apenas Java). Não é necessário instalar Rust nem as outras linguagens.

### Opção 1 — Mais rápida (via `npx`, sem baixar o código-fonte do motor Rust)

```bash
npx @diasgarcia/beremiz new meus-estudos
cd meus-estudos
```

### Opção 2 — Via Fork / Clone no GitHub (também funciona sem Node.js)

```bash
git clone https://github.com/diasgarcia/beremiz.git
cd beremiz
```

*(Com Rust instalado, o launcher compila `engine/` localmente na primeira execução; sem Rust, baixa automaticamente o binário oficial da Release validando SHA-256.)*

### Primeiros passos no editor

1. Abra a pasta no seu editor preferido (VS Code, Neovim, Cursor, IntelliJ...).
2. Abra seu agente de código compatível com `AGENTS.md` + `.agents/skills/` (OpenCode, Antigravity, Claude Code, Codex, Cursor).
3. Diga **"oi"** ou acione a skill **`continuar`**.
4. O **Beremiz** perguntará qual linguagem você deseja usar, validará o ambiente, preparará `trilhas/<linguagem>/` e criará a teoria + primeiro exercício.

---

## Linguagens suportadas

### Tier 1 — Packs Oficiais (Top 5 LeetCode)
Prontos de fábrica com SDK didática, template, checagem de tipos/compilação, lint pedagógico via AST (`tree-sitter`) e guia idiomático de revisão:

- **Python** (`python`)
- **C++** (`cpp` — C++20)
- **Java** (`java` — JDK 17+ / Maven)
- **TypeScript** (`typescript`)
- **JavaScript** (`javascript`)

### Tier 2 — Modo Universal (Qualquer Linguagem)
Quer estudar em **Go, Rust, C#, Ruby, Lua, Zig, Elixir ou até AWK**? Basta dizer o nome da linguagem no onboarding: o Beremiz valida o runtime local, gera um pack sob medida em `.beremiz/linguagens-locais/<lang>/` conectado ao protocolo universal `BEREMIZ_EVENT` e o motor calcula CCN automaticamente (via AST `tree-sitter` quando suportado, ou via analisador léxico universal).

---

## Roadmap de Módulos

| Módulo | Tema | Exemplos de Bosses (LeetCode) |
|---|---|---|
| 01 | Arrays e loops | #1480 Running Sum, #485 Max Consecutive Ones, #724 Find Pivot Index |
| 02 | Strings | #125 Valid Palindrome, #14 Longest Common Prefix, #344 Reverse String |
| 03 | HashMap e HashSet | #217 Contains Duplicate, #242 Valid Anagram, #1 Two Sum, #49 Group Anagrams |
| 04 | Dois ponteiros | #167 Two Sum II, #11 Container With Most Water, #15 3Sum |
| 05 | Janela deslizante | #121 Best Time to Buy and Sell Stock, #3 Longest Substring Without Repeating Characters, #424 Longest Repeating Character Replacement |
| 06 | Pilha e fila | #20 Valid Parentheses, #155 Min Stack, #739 Daily Temperatures |
| 07 | Busca binária | #704 Binary Search, #35 Search Insert Position, #33 Search in Rotated Sorted Array, #875 Koko Eating Bananas |
| 08 | Recursão e backtracking | #509 Fibonacci Number, #78 Subsets, #46 Permutations, #39 Combination Sum |
| 09 | Lista encadeada | #206 Reverse Linked List, #21 Merge Two Sorted Lists, #141 Linked List Cycle, #19 Remove Nth Node From End |
| 10 | Árvores | #104 Maximum Depth, #226 Invert Binary Tree, #102 Level Order Traversal, #98 Validate BST |
| 11 | Grafos | #200 Number of Islands, #133 Clone Graph, #207 Course Schedule, #994 Rotting Oranges |

---

## Skills disponíveis (`.agents/skills/`)

Toda interação é centralizada em skills padrão aberto:

| Skill | Finalidade |
|---|---|
| `continuar` | Onboarding (se sem linguagem) ou mostra exatamente o próximo passo |
| `validar` | Executa compilação/tipos, testes, CCN e lint pedagógico (objetivo) |
| `revisar` | Fluxo completo: valida, revisa código/clean code/complexidade e libera o próximo exercício |
| `dica` | Dica progressiva do nível 1 ao 5 sem entregar a solução prematuramente |
| `proximo` | Cria exatamente um próximo exercício se o atual estiver aprovado |
| `analisar` | Executa o exercício com foco em CCN, restrições e observação empírica de escala Big-O |
| `progresso` | Exibe o estado da trilha, competências dominadas e Bosses vencidos |
| `simular` | Prova de mesa guiada passo a passo antes ou durante a implementação |
| `vida-real` | Etapa opcional pós-módulo com cenários práticos liberando a biblioteca padrão |
| `quiz-do-modulo` | Quiz interativo (uma pergunta por vez) sobre o módulo |
| `retrospectiva-do-modulo` | Balanço baseado em evidências de um módulo concluído |
| `leetcode` | Consulta e verifica Bosses reais do LeetCode compatíveis com o progresso |
| `poliglota` | Abre uma nova trilha em outra linguagem ou revisita Bosses em outro idioma |
| `commit` | Valida branch e escopo via `guardiao-git` antes de criar um commit seguro |

---

## Estrutura do Projeto

```text
beremiz/
├── AGENTS.md               ← contrato universal do Beremiz
├── PROGRESSO.md            ← visão humana gerada de .beremiz/estado.json
├── .agents/skills/         ← 14 skills no padrão aberto Agent Skills
├── .beremiz/               ← agentes, regras, currículo (11 módulos), packs e estado
├── engine/                 ← motor cross-platform em Rust (tree-sitter CCN, lint AST, tabela)
├── scripts/                ← launchers beremiz.ps1 (Windows) e beremiz.sh (Linux/macOS)
└── trilhas/                ← seu código isolado por linguagem (ex: trilhas/python/, trilhas/java/)
```

---

**Licença:** GNU Affero General Public License v3.0 ([LICENSE](LICENSE)). Projeto educacional gratuito destinado ao estudo progressivo.
