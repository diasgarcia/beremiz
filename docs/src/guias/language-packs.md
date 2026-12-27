# Language Packs (Tier 1 e Tier 2)

Toda linguagem no Beremiz segue o mesmo contrato declarativo (`pack.json`, `revisor.md`, `sdk/` e `template/`), permitindo estudar tanto no Top 5 oficial quanto em qualquer outra linguagem instalada na sua máquina.

## Tier 1 — Packs oficiais (`.beremiz/linguagens/`)

| Linguagem | ID | Check / Compilação | Execução | Restrições AST em `fundamentos` |
| --- | --- | --- | --- | --- |
| **Python** | `python` | `python -m py_compile` | `python {file}` | `sum`, `map`, `filter`, `reduce`, `sorted`, `Counter`, `re`, `bisect`, `itertools` |
| **C++20** | `cpp` | `g++ -std=c++20 -O2 -Wall -Wextra` | `{temp_bin}` | `accumulate`, `transform`, `sort`, `unordered_map`, `regex`, `lower_bound` |
| **Java 17+** | `java` | `javac -encoding UTF-8` | `java -cp ... {java_class}` | `stream`, `Collectors`, `Arrays`, `sort`, `HashMap`, `Pattern`, `binarySearch` |
| **TypeScript** | `typescript` | Node 22+ nativo | `node {file}` | `map`, `filter`, `reduce`, `forEach`, `sort`, `Map`, `Set`, `RegExp` |
| **JavaScript** | `javascript` | `node --check` | `node {file}` | `map`, `filter`, `reduce`, `forEach`, `sort`, `Map`, `Set`, `RegExp` |

Cada pack inclui um `revisor.md` com as convenções idiomáticas da linguagem (ex.: `readonly` em TypeScript, `const std::vector<T>&` em C++, `StringBuilder` em Java, type hints e PEP 8 em Python) e separa automaticamente o arquivo de solução (`exercicios/` ou `src/main/java/`) do arquivo de testes (`testes/` ou `src/test/java/`).

## Tier 2 — Modo universal (`.beremiz/linguagens-locais/`)

Se você pedir **Go, Rust, C#, Ruby, Lua, Zig, Elixir, PHP ou AWK** no onboarding:

1. O Beremiz verifica se o runtime/compilador está instalado.
2. Cria um pack local em `.beremiz/linguagens-locais/<id>/`:
   - `pack.json` com comandos de `doctor`, `check` (opcional), `run` e configuração `ccn_heuristico`.
   - `sdk` mínimo (~15 a 30 linhas na linguagem) imprimindo linhas `BEREMIZ_EVENT {...}` no `stdout`.
   - `revisor.md` com as convenções idiomáticas daquela linguagem.
3. Executa `init --lang <id>` e valida com um teste rápido.

### Como o CCN funciona no Tier 2

- Para **Go, Rust, C, C# e Ruby**, a gramática `tree-sitter` já vem linkada no binário `beremiz-engine` — basta declarar `"gramatica_ccn": "go"` (ou `"rust"`, `"c"`, `"csharp"`, `"ruby"`) no `pack.json` para obter análise **AST exata**.
- Para qualquer outra linguagem (**AWK, Lua, Elixir, Zig, Haskell...**), use `"gramatica_ccn": "heuristico"`: o motor aplica o analisador léxico universal (ignora strings e comentários configurados no `pack.json` e conta palavras-chave/operadores de decisão), rotulando claramente como `(heuristico)`.

## Modo poliglota (`trilhas/<linguagem>/`)

Como cada linguagem fica isolada em `trilhas/<linguagem>/`, você pode usar a skill **`poliglota`** para:

- Abrir uma nova linguagem sem perder o progresso da anterior.
- Alternar a `trilha_ativa` em `.beremiz/estado.json`.
- Refazer apenas os **Bosses do LeetCode** de módulos já vencidos em outra linguagem para provar que dominou o algoritmo, não apenas a sintaxe.
