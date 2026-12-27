# Motor Rust e Protocolo NDJSON

O núcleo determinístico do projeto é o binário **`beremiz-engine`** (escrito em Rust em `engine/`), responsável por executar testes, medir Complexidade Ciclomática (CCN), aplicar lint pedagógico via AST, observar crescimento empírico Big-O e manter `PROGRESSO.md` sincronizado com `.beremiz/estado.json`.

## Comandos do motor

Você pode chamar o motor via `beremiz` (quando instalado via npm), `npx @diasgarcia/beremiz@latest` ou pelos launchers `.\scripts\beremiz.ps1` / `./scripts/beremiz.sh`:

| Comando | Finalidade |
| --- | --- |
| `new [pasta] [--agent <id>] [--force]` | Cria um workspace limpo de estudos a partir do scaffold embutido (sem `engine/`) e configura o adaptador do agente |
| `setup-agent <id>` | Adiciona o adaptador fino do agente escolhido (`opencode`, `claude`, `cursor`, `copilot`, `padrao`, `todos`) no workspace atual |
| `update [--dry-run]` | Atualiza arquivos da plataforma (`AGENTS.md`, skills, agentes, currículo, packs e scripts) preservando `trilhas/`, `estado.json` e `armadilhas.json` |
| `doctor --lang <id> [--json]` | Valida se o compilador/runtime do Language Pack está instalado |
| `init --lang <id> [--json]` | Materializa `trilhas/<id>/` e inicializa `.beremiz/estado.json` + `PROGRESSO.md` |
| `run [arquivo] [--lang <id>] [--file <path>] [--modulo <id>] [--json]` | Compila/valida, executa testes, calcula CCN, aplica lint AST e observa escala (aceita qualquer exercício anterior) |
| `ccn --file <path> --gramatica <g> --methods <m1,m2> --limit <n>` | Mede CCN isoladamente em qualquer arquivo |
| `status [--json]` | Verifica consistência entre `estado.json`, arquivos no disco e branch Git atual |
| `sync-progresso` | Regenera `PROGRESSO.md` a partir de `.beremiz/estado.json` |
| `packs [--json]` | Lista todos os Language Packs Tier 1 e Tier 2 disponíveis |

## Protocolo universal NDJSON (`BEREMIZ_EVENT`)

Qualquer linguagem que consiga imprimir linhas JSON no `stdout` com o prefixo `BEREMIZ_EVENT ` se integra automaticamente ao motor:

```json
BEREMIZ_EVENT {"tipo":"inicio","arquivo":"trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py","limite_ccn":3,"metodos":["somar"],"modo":"fundamentos"}
BEREMIZ_EVENT {"tipo":"teste","caso":"array comum","esperado":"15","obtido":"15","passou":true,"duracao_ns":4200}
BEREMIZ_EVENT {"tipo":"escala","caso":"n=100","n":100,"duracao_ns":12000}
BEREMIZ_EVENT {"tipo":"escala","caso":"n=1000","n":1000,"duracao_ns":115000}
BEREMIZ_EVENT {"tipo":"fim"}
```

- Linhas comuns de debug (`print`, `console.log`, `System.out.println`) sem o prefixo são preservadas separadamente e **não quebram o protocolo**.
- `modo` aceita `"fundamentos"` (padrão — ativa lint pedagógico do módulo) ou `"vida_real"` (desativa proibições da biblioteca padrão).

## Análise de CCN em duas camadas

1. **Camada AST (`tree-sitter`):** 10 gramáticas linkadas estaticamente no binário (`python`, `cpp`, `java`, `typescript`, `javascript`, `go`, `rust`, `c`, `csharp`, `ruby`). Ignora comentários, strings e funções aninhadas.
2. **Camada heurística (fallback universal):** remove comentários/strings configurados no `pack.json`, isola o corpo da função e conta palavras-chave e operadores de decisão (`&&`, `||`, `??`).

Status possíveis na tabela: `OK`, `ALERTA` (informativo, não reprova), `SKIP` (quando algum teste falhou), `INDISP` (arquivo inacessível) e `ERRO` (função não encontrada).

## Lint pedagógico via AST e observação de escala

- **Lint pedagógico (`REGRA`):** cruza `restricoes_abstratas` do módulo com `restricoes_ast` do `pack.json`, inspecionando apenas nós reais da AST (nunca comentários ou strings). É desligado automaticamente em `modo: "vida_real"`.
- **Observação empírica de Big-O (`ESCALA`):** compara razões de tempo entre o menor e o maior `n` medidos e classifica em `O(1) / O(n)`, `O(n log n)` ou `possível O(n²)+`. **Nunca reprova os testes** — serve exclusivamente como sinal para o `revisor` e o aluno.
