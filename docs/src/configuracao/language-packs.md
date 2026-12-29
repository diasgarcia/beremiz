# Language Packs (Tier 1 e Tier 2)

Toda linguagem no Beremiz segue o mesmo contrato declarativo (`pack.json`, `revisor.md`, `sdk/` e `template/`). Isso permite usar os 5 packs oficiais prontos ou criar suporte para qualquer outra linguagem instalada na sua máquina.

## Tier 1 — Packs oficiais (`.beremiz/linguagens/`)

| Linguagem | ID | Check / Compilação | Execução | Restrições AST em `fundamentos` |
| --- | --- | --- | --- | --- |
| **Python** | `python` | `python -m py_compile` | `python {file}` | `sum`, `map`, `filter`, `reduce`, `sorted`, `Counter`, `re`, `bisect`, `itertools` |
| **C++20** | `cpp` | `g++ -std=c++20 -O2 -Wall -Wextra` | `{temp_bin}` | `accumulate`, `transform`, `sort`, `unordered_map`, `regex`, `lower_bound` |
| **Java 17+** | `java` | `javac -encoding UTF-8` | `java -cp ... {java_class}` | `stream`, `Collectors`, `Arrays`, `sort`, `HashMap`, `Pattern`, `binarySearch` |
| **TypeScript** | `typescript` | Node 22+ nativo | `node {file}` | `map`, `filter`, `reduce`, `forEach`, `sort`, `Map`, `Set`, `RegExp` |
| **JavaScript** | `javascript` | `node --check` | `node {file}` | `map`, `filter`, `reduce`, `forEach`, `sort`, `Map`, `Set`, `RegExp` |

Cada pack oficial traz:

- **`pack.json`:** comandos de `doctor`, `check`, `run`, gramática CCN e mapa de restrições AST por módulo.
- **`sdk/`:** biblioteca leve que emite eventos NDJSON `BEREMIZ_EVENT` e mede escala com *warm-up* + mediana de 3 execuções.
- **`revisor.md`:** guia idiomático da linguagem (`readonly` em TS, `const std::vector<T>&` em C++, `StringBuilder` em Java, type hints e PEP 8 em Python).
- **`template/`:** estrutura inicial de pastas criada por `beremiz init --lang <id>`.

Para listar os packs detectados no seu workspace:

```bash
beremiz packs
beremiz packs --json
```

---

## Tier 2 — Modo universal (`.beremiz/linguagens-locais/`)

Quer estudar em **Go, Rust, C#, Ruby, Lua, Zig, Elixir, PHP ou AWK**? Basta informar a linguagem no onboarding:

1. O Beremiz confirma se o compilador/runtime existe no seu sistema.
2. Gera um pack local em `.beremiz/linguagens-locais/<id>/` (preservado em `beremiz update`):
   - `pack.json` com `doctor`, `check` (opcional), `run` e `ccn_heuristico`.
   - `sdk` mínimo (~15 a 30 linhas) imprimindo `BEREMIZ_EVENT {...}` no `stdout`.
   - `revisor.md` com convenções idiomáticas da linguagem.
3. Executa `beremiz init --lang <id>` e valida com um smoke-test.

### Como o CCN funciona no Tier 2

| Linguagens | Valor de `gramatica_ccn` | Modo de análise |
| --- | --- | --- |
| Go, Rust, C, C#, Ruby | `"go"`, `"rust"`, `"c"`, `"csharp"`, `"ruby"` | **AST exata** (`tree-sitter` já linkado no binário) |
| AWK, Lua, Elixir, Zig, Haskell e qualquer outra | `"heuristico"` | **Analisador léxico universal** (ignora strings/comentários e conta palavras-chave/operadores de decisão) |

O resultado da tabela deixa o modo sempre transparente: `(ast)` ou `(heuristico)`.
