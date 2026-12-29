# Comandos da CLI

Todos os comandos abaixo podem ser executados de três formas equivalentes:

| Forma | Comando base | Quando usar |
| --- | --- | --- |
| **CLI global** | `beremiz <comando>` | Após `npm install -g @diasgarcia/beremiz` (mais prático no dia a dia) |
| **Via `npx`** | `npx @diasgarcia/beremiz@latest <comando>` | Sem instalação global ou para criar/atualizar sempre com a versão mais recente |
| **Launchers locais** | `.\scripts\beremiz.ps1 <comando>` / `./scripts/beremiz.sh <comando>` | Ambientes sem Node.js ou clones do repositório principal |

## Opções globais

Disponíveis em qualquer subcomando:

| Flag | Descrição |
| --- | --- |
| `--root <DIR>` | Define o diretório raiz do workspace Beremiz (por padrão, procura `.beremiz/` subindo a partir do diretório atual) |
| `--json` | Emite a saída completa em JSON estruturado (ideal para agentes e automação) |
| `-V`, `--version` | Exibe a versão do `beremiz-engine` |
| `-h`, `--help` | Exibe ajuda geral ou de um subcomando específico (`beremiz run --help`) |

> Defina a variável de ambiente `NO_COLOR=1` para desativar cores ANSI na tabela humana.

## Resumo dos subcomandos

| Comando | Descrição |
| --- | --- |
| `beremiz new [destino]` | Cria um novo workspace limpo de estudos (sem `engine/`) e configura o agente |
| `beremiz setup-agent <agente>` | Adiciona ou troca o adaptador fino de um agente no workspace atual |
| `beremiz doctor --lang <id>` | Verifica se o compilador/runtime da linguagem está instalado e acessível |
| `beremiz init --lang <id>` | Materializa `trilhas/<id>/` a partir do Language Pack e inicializa `estado.json` |
| `beremiz run [arquivo]` | Compila/valida, roda testes, mede CCN, aplica lint AST e observa escala Big-O |
| `beremiz ccn --file <arq> ...` | Mede apenas a Complexidade Ciclomática (CCN) de métodos em um arquivo |
| `beremiz status` | Valida consistência entre `.beremiz/estado.json`, arquivos no disco e branch Git |
| `beremiz sync-progresso` | Regenera `PROGRESSO.md` a partir de `.beremiz/estado.json` |
| `beremiz update` | Atualiza regras, skills, packs, SDKs e scripts preservando seu progresso |
| `beremiz packs` | Lista todos os Language Packs disponíveis (Tier 1 e Tier 2) |

---

## `beremiz new [destino]`

Cria um novo workspace limpo a partir do scaffold embutido no binário.

| Argumento / Flag | Descrição |
| --- | --- |
| `[destino]` | Pasta de destino (padrão: `.` — diretório atual). |
| `--agent <ID>` | Seleciona o adaptador de agente (`opencode`, `claude`, `cursor`, `copilot`, `padrao`, `todos`). Se omitido em terminal interativo, pergunta qual usar; com `--json`, assume `padrao`. |
| `--force` | Sobrescreve arquivos existentes no diretório de destino. |

```bash
npx @diasgarcia/beremiz@latest new meus-estudos
npx @diasgarcia/beremiz@latest new leetcode-py --agent opencode
beremiz new . --agent cursor --force
```

---

## `beremiz setup-agent <agente>`

Adiciona o adaptador fino do agente escolhido em um workspace já existente (inclusive em Fork/Clone).

| Argumento | Valores aceitos |
| --- | --- |
| `<agente>` | `opencode`, `claude`, `cursor`, `copilot`, `padrao`, `todos` |

```bash
beremiz setup-agent opencode
beremiz setup-agent claude
beremiz setup-agent todos
```

---

## `beremiz doctor --lang <id>`

Executa o comando de verificação definido no `pack.json` da linguagem e retorna código de saída `0` se disponível ou `1` se ausente (com dica de instalação).

```bash
beremiz doctor --lang python
beremiz doctor --lang java --json
```

---

## `beremiz init --lang <id>`

Materializa a estrutura inicial em `trilhas/<id>/` (copiando o SDK e template do Language Pack), define `trilha_ativa` em `.beremiz/estado.json` e sincroniza `PROGRESSO.md`.

```bash
beremiz init --lang python
beremiz init --lang typescript --json
```

---

## `beremiz run [arquivo]`

Executa o pipeline completo de validação: pareia solução ↔ testes, compila/verifica sintaxe, roda os testes via `BEREMIZ_EVENT`, calcula CCN, aplica lint pedagógico AST (em `modo: "fundamentos"`) e observa escala empírica Big-O.

| Argumento / Flag | Descrição |
| --- | --- |
| `[arquivo]` | Atalho posicional para rodar qualquer exercício específico (inclusive anteriores ou de Vida Real). Se omitido, usa `arquivo_atual` de `.beremiz/estado.json`. |
| `--file <CAMINHO>` | Equivalente nomeado ao argumento posicional `[arquivo]`. |
| `--lang <ID>` | Sobrescreve a linguagem ativa em `estado.json`. |
| `--modulo <ID>` | Sobrescreve o módulo usado para consultar restrições pedagógicas. |

```bash
# Valida o exercício ativo no estado.json
beremiz run

# Revalida um exercício anterior ou uma prática de Vida Real
beremiz run trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py
beremiz run trilhas/python/vida_real/03_hashmap_e_hashset/pratica_01.py

# Saída estruturada para o subagente verificador
beremiz run --json
```

**Códigos de saída:** `0` quando compilação, execução limpa (`fim`), testes e lint AST passam; `1` em qualquer falha. `CCN ALERTA` e `ESCALA INFO` nunca alteram o código de saída.

---

## `beremiz ccn`

Mede isoladamente a Complexidade Ciclomática (CCN) de um ou mais métodos sem executar testes.

| Flag | Obrigatória | Descrição |
| --- | :-: | --- |
| `--file <CAMINHO>` | Sim | Caminho do arquivo de código-fonte. |
| `--gramatica <NOME>` | Sim | Gramática `tree-sitter` (`python`, `cpp`, `java`, `typescript`, `javascript`, `go`, `rust`, `c`, `csharp`, `ruby`) ou `heuristico`. |
| `--methods <M1,M2>` | Sim | Lista de funções/métodos separada por vírgula. |
| `--limit <N>` | Não | Teto informativo de CCN (padrão: `5`). |

```bash
beremiz ccn --file trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py --gramatica python --methods somar --limit 3
```

---

## `beremiz status`

Verifica a consistência entre `.beremiz/estado.json`, os arquivos reais de solução/teste no disco e a branch Git atual (comparando com a branch esperada `trilha/<lang>/modulo-NN-slug`).

```bash
beremiz status
beremiz status --json
```

**Códigos de saída:** `0` se não houver inconsistências; `1` se encontrar divergências.

---

## `beremiz sync-progresso`

Regenera `PROGRESSO.md` na raiz do workspace a partir da fonte da verdade `.beremiz/estado.json`.

```bash
beremiz sync-progresso
```

---

## `beremiz update`

Atualiza arquivos da plataforma (`AGENTS.md`, `.agents/skills/`, `.beremiz/agentes/`, `.beremiz/regras/`, `.beremiz/curriculo/`, `.beremiz/linguagens/`, SDKs oficiais e `scripts/`) preservando intactos `trilhas/`, `README.md`, `PROGRESSO.md`, `.beremiz/estado.json`, `.beremiz/armadilhas.json` e `.beremiz/linguagens-locais/`.

| Flag | Descrição |
| --- | --- |
| `--dry-run` | Apenas mostra quais arquivos seriam criados ou atualizados, sem alterar o disco. |
| `--force` | Permite sobrescrever mesmo se a CLI instalada for mais antiga que `versao_plataforma` em `.beremiz/estado.json` (downgrade). |

```bash
# Pré-visualizar mudanças com a versão mais recente publicada no npm
npx @diasgarcia/beremiz@latest update --dry-run

# Aplicar atualização no workspace atual
npx @diasgarcia/beremiz@latest update
```

---

## `beremiz packs`

Lista todos os Language Packs detectados (Tier 1 oficiais em `.beremiz/linguagens/` e Tier 2 locais em `.beremiz/linguagens-locais/`), exibindo ID, tier, nome e gramática CCN.

```bash
beremiz packs
beremiz packs --json
```
