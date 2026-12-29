# Motor Rust e protocolo NDJSON

O núcleo determinístico da plataforma é o binário **`beremiz-engine`** (escrito em Rust em `engine/`). Ele elimina subjetividade da validação executando compilação, testes, CCN, lint pedagógico e escala empírica com a mesma semântica em qualquer linguagem.

> Para a lista completa de comandos e flags do terminal, veja [Comandos da CLI](cli.md).

## Arquitetura de validação (`beremiz run`)

```text
arquivo de solução  ──►  pareamento solução ↔ testes
                              │
        ┌─────────────────────┴─────────────────────┐
        ▼                                           ▼
  arquivo de testes                         arquivo de solução
  • check / compilação                      • lint pedagógico AST (modo fundamentos)
  • execução com timeout                    • CCN (tree-sitter ou heurístico)
  • leitura NDJSON (BEREMIZ_EVENT)
        └─────────────────────┬─────────────────────┘
                              ▼
                  tabela unificada ou JSON
```

- **Proteção contra travamento de pipe:** `stdout` e `stderr` são drenados em threads dedicadas com teto de 4 MB, evitando deadlock de buffer do sistema operacional mesmo em saídas longas.
- **Detecção de interrupção no meio da suíte:** se um teste lançar exceção não tratada antes do evento `fim`, o motor marca `RESUMO FAIL`, pula o CCN (`SKIP`) e exibe o traceback limpo (sem linhas `BEREMIZ_EVENT`).
- **Tabela compacta sem quebra:** colunas longas são truncadas preservando início e fim (ex.: `[9, 8, ... 1, 0]`); quando um teste truncado falha, o motor imprime a seção `Detalhes de falhas com saida longa` logo abaixo da tabela.

---

## Protocolo universal NDJSON (`BEREMIZ_EVENT`)

Qualquer linguagem capaz de escrever linhas JSON no `stdout` com o prefixo `BEREMIZ_EVENT ` se integra nativamente ao motor:

```json
BEREMIZ_EVENT {"tipo":"inicio","arquivo":"trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py","limite_ccn":3,"metodos":["somar"],"modo":"fundamentos"}
BEREMIZ_EVENT {"tipo":"teste","caso":"array comum","esperado":"15","obtido":"15","passou":true,"duracao_ns":4200}
BEREMIZ_EVENT {"tipo":"escala","caso":"n=2000","n":2000,"duracao_ns":151900}
BEREMIZ_EVENT {"tipo":"escala","caso":"n=20000","n":20000,"duracao_ns":1640000}
BEREMIZ_EVENT {"tipo":"fim"}
```

| Evento | Campos principais | Função |
| --- | --- | --- |
| `inicio` | `arquivo`, `limite_ccn`, `metodos`, `modo` | Declara o arquivo de solução alvo, limite de CCN e modo (`"fundamentos"` ou `"vida_real"`) |
| `teste` | `caso`, `esperado`, `obtido`, `passou`, `duracao_ns` | Registra o resultado objetivo de um caso de teste |
| `escala` | `caso`, `n`, `duracao_ns` | Registra a duração mediana (em nanossegundos) para um tamanho de entrada `n` |
| `fim` | *(nenhum)* | Confirma encerramento normal da suíte de testes |

- Impressões comuns de debug (`print`, `console.log`, `System.out.println`) sem o prefixo — inclusive `print(..., end="")` antes de um evento — são separadas em `linhas_debug` e exibidas sem quebrar o parser.

---

## Separação solução ↔ testes

O motor resolve o par de arquivos em três passos:

1. Lê o par explícito em `.beremiz/estado.json` (`arquivo_atual` e `arquivo_teste_atual`).
2. Quando um arquivo arbitrário é passado (`beremiz run <arquivo>`), deriva o par pela convenção da linguagem:
   - `exercicios/<mod>/<arq>` ↔ `testes/<mod>/test_<arq>` (Python/JS/TS/C++)
   - `vida_real/<mod>/<arq>` ↔ `testes/vida_real/<mod>/test_<arq>`
   - `src/main/java/.../<Classe>.java` ↔ `src/test/java/.../<Classe>Test.java` (Java)
3. Se não houver par separado, executa em modo legado (arquivo único), mantendo 100% de retrocompatibilidade.

---

## Análise de CCN em duas camadas

1. **Camada AST (`tree-sitter`):** 10 gramáticas compiladas estaticamente no binário (`python`, `cpp`, `java`, `typescript`, `javascript`, `go`, `rust`, `c`, `csharp`, `ruby`). Ignora comentários, strings e funções aninhadas.
2. **Camada heurística (fallback universal):** remove strings e comentários definidos no `pack.json`, isola o corpo da função e contabiliza palavras-chave e operadores de decisão (`&&`, `||`, `??`).

| Status | Significado | Bloqueia aprovação? |
| --- | --- | :-: |
| `OK` | CCN dentro do teto sugerido pelo exercício | Não |
| `ALERTA` | CCN acima do teto sugerido — sinal para o revisor e o aluno | **Não** |
| `SKIP` | Algum teste falhou ou a execução foi interrompida antes do `fim` | *(testes falharam)* |
| `INDISP` | Arquivo inacessível ou gramática não configurada | Não |
| `ERRO` | Função declarada em `metodos` não encontrada no arquivo de solução | Não |

---

## Lint pedagógico via AST e escala Big-O

### Lint pedagógico (`REGRA`)

- Ativo somente quando `"modo": "fundamentos"`; desligado automaticamente em `"modo": "vida_real"`.
- Cruza `restricoes_abstratas` do módulo em `.beremiz/curriculo/modulos/` com `restricoes_ast` do `pack.json`.
- Inspeciona exclusivamente nós reais da árvore sintática do arquivo de solução (nunca comentários, docstrings ou literais de string).

### Observação empírica de escala (`ESCALA`)

- Os SDKs executam **1 aquecimento (*warm-up*) + mediana de 3 execuções** (pulando repetições extras se o *warm-up* já passou de 250 ms para não atrasar testes lentos).
- O motor exibe as durações medianas reais (`µs`, `ms` ou `s`), calcula o expoente empírico entre duas escalas de `n` e classifica em:
  - `O(1) / O(log n)`
  - `O(n)`
  - `O(n log n)`
  - `possível O(n²)+`
- **Sempre não bloqueante:** nunca reprova os testes; serve como evidência empírica na conversa de revisão.
