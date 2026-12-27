# Contrato de Language Packs (Tier 1 e Tier 2)

Cada linguagem no Beremiz segue um contrato declarativo único — seja um **Pack Oficial (Tier 1)** em `.beremiz/linguagens/<id>/` ou um **Pack Local (Tier 2 — Modo Universal)** em `.beremiz/linguagens-locais/<id>/`.

---

## Estrutura de um Language Pack

```text
<id>/
├── pack.json         # Contrato executável (comandos, extensões, regras pedagógicas)
├── revisor.md        # Guia idiomático da linguagem para o papel Revisor
├── sdk/              # Harness mínimo que emite linhas BEREMIZ_EVENT no stdout
└── template/         # Estrutura inicial copiada para trilhas/<id>/ no init
```

---

## Schema de `pack.json`

```json
{
  "id": "python",
  "nome": "Python",
  "tier": "oficial",
  "extensoes": [".py"],
  "gramatica_ccn": "python",
  "doctor": {
    "comando": "python",
    "args": ["--version"],
    "dica_instalacao": "Instale Python 3.11+ em https://www.python.org/downloads/"
  },
  "check": {
    "comando": "python",
    "args": ["-m", "py_compile", "{file}"]
  },
  "run": {
    "comando": "python",
    "args": ["{file}"],
    "env": {
      "PYTHONPATH": "{trilha_dir}"
    }
  },
  "timeout_segundos": 15,
  "convencoes": {
    "arquivo_exercicio": "exercicio_{nn}.py",
    "arquivo_vida_real": "pratica_{nn}.py",
    "estilo_comentario": "docstring_python"
  },
  "restricoes_ast": {
    "sem_metodos_prontos_colecao": ["sum", "map", "filter", "reduce", "sorted", "Counter"],
    "sem_ordenacao_pronta": ["sorted", "sort"],
    "sem_hash_antes_modulo_3": ["dict", "set", "defaultdict", "Counter"],
    "sem_regex": ["re"]
  },
  "ccn_heuristico": {
    "comentario_linha": "#",
    "palavras_decisao": ["if", "elif", "for", "while", "and", "or", "except", "case"]
  }
}
```

### Placeholders suportados em `check` e `run`
- `{file}`: caminho absoluto do arquivo do exercício.
- `{file_rel}`: caminho relativo à raiz da trilha (`trilhas/<id>/`).
- `{file_stem}`: nome do arquivo sem extensão.
- `{file_dir}`: diretório onde está o arquivo do exercício.
- `{trilha_dir}`: diretório raiz da trilha (`trilhas/<id>`).
- `{root_dir}`: diretório raiz do repositório Beremiz.
- `{java_class}`: nome qualificado de classe Java derivado de `src/main/java/...` (útil para Java/Maven).
- `{temp_bin}`: caminho de binário temporário gerenciado pelo motor (útil para linguagens compiladas como C++, C, Rust, Zig).

---

## Criando um Pack Tier 2 (Modo Universal — ex.: AWK, Lua, Go, Rust, Zig)

Quando o aluno escolher uma linguagem fora do Tier 1:
1. Confirme no terminal que o runtime/compilador está instalado.
2. Crie `.beremiz/linguagens-locais/<id>/pack.json` com:
   - `"tier": "universal"`,
   - `"gramatica_ccn"`: use `"go"`, `"rust"`, `"c"`, `"csharp"`, `"ruby"` se suportada via `tree-sitter`, ou `"heuristico"` para qualquer outra linguagem (ex.: AWK, Lua, Elixir, Zig, Haskell),
   - `ccn_heuristico` preenchido com delimitadores de comentário e palavras-chave de decisão da linguagem.
3. Crie um `sdk` mínimo (~15–30 linhas na linguagem) que imprima:
   - `BEREMIZ_EVENT {"tipo":"inicio","arquivo":"...","limite_ccn":3,"metodos":["..."],"modo":"fundamentos"}`
   - `BEREMIZ_EVENT {"tipo":"teste","caso":"...","esperado":"...","obtido":"...","passou":true,"duracao_ns":0}`
   - `BEREMIZ_EVENT {"tipo":"fim"}`
4. Crie `revisor.md` com as convenções idiomáticas da linguagem.
5. Rode `beremiz-engine init --lang <id>` e valide com um teste simples.
