# Skills e Fluxo de Agentes

O Beremiz segue o padrão aberto **`AGENTS.md` + `.agents/skills/`**, descoberto nativamente por OpenCode, Antigravity, Claude Code, Codex e Cursor — sem arquivos proprietários duplicados.

## Papéis canônicos (`.beremiz/agentes/`)

| Papel | Responsabilidade | Edita código do aluno? |
| --- | --- | --- |
| `beremiz` | Orquestrador principal, onboarding, teoria, ritmo e prova de mesa | Nunca implementa solução |
| `verificador` | Execução 100% objetiva via `beremiz-engine run --json` | Não |
| `revisor` | Correção lógica, idioma da linguagem, clean code, complexidade e armadilhas | Não |
| `criador-exercicio` | Cria exatamente 1 próximo exercício (fundamentos ou vida real) | Cria apenas o novo arquivo com stub |
| `guardiao-git` | Único autorizado a criar commits explícitos na branch correta | Não |

## Todas as 14 skills (`.agents/skills/`)

### Ciclo principal
- **`continuar`**: conduz o onboarding (se sem linguagem ativa) ou mostra exatamente o próximo passo permitido.
- **`validar`**: executa `verificador` via `beremiz-engine` sem revisar estilo nem avançar a trilha.
- **`revisar`**: executa `verificador` → `revisor` → aprova, atualiza `.beremiz/estado.json` + `PROGRESSO.md` e libera o próximo exercício (ou oferece `vida-real` ao fechar o módulo).
- **`proximo`**: verifica se o exercício atual está aprovado e cria exatamente 1 próximo exercício.
- **`analisar`**: executa o exercício explicando em detalhe CCN, restrições AST e observação empírica de escala Big-O.
- **`progresso`**: exibe competências dominadas, pendentes, Bosses vencidos, armadilhas ativas e consistência com o disco.

### Aprendizado ativo e desbloqueio
- **`dica`**: aplica a escala progressiva unificada (níveis 1 a 5).
- **`simular`**: conduz uma prova de mesa guiada passo a passo em uma entrada pequena antes de voltar ao código.
- **`quiz-do-modulo`**: faz perguntas conceituais (uma por vez) calibradas pela teoria e exercícios concluídos.
- **`retrospectiva-do-modulo`**: gera balanço baseado estritamente em evidências ao encerrar um módulo.
- **`leetcode`**: filtra e conecta competências dominadas a problemas reais do LeetCode (`easy`, `medium`, `hard`).

### Expansão e versionamento
- **`vida-real`**: ativa ou continua a prática opcional pós-módulo liberando métodos prontos da biblioteca padrão.
- **`poliglota`**: abre uma nova trilha em outra linguagem ou alterna entre trilhas existentes.
- **`commit`**: valida branch e escopo via `guardiao-git` e cria no máximo 1 commit explícito.

## Escala unificada de dicas (1 a 5)

Definida em `.beremiz/regras/dicas.md`:

1. **Nível 1 (padrão):** pergunta curta de raciocínio ou caso extremo.
2. **Nível 2:** indicação do conceito ou micro-simulação manual.
3. **Nível 3:** passos gerais em linguagem natural (sem código).
4. **Nível 4:** pseudocódigo parcial com lacunas.
5. **Nível 5:** solução explicada linha a linha — somente após tentativas e dicas anteriores, mediante pedido explícito; registra a competência para reforço antes do Boss.

## Disciplina Git multi-trilha

- Branches de estudo seguem o formato `trilha/<linguagem>/modulo-<NN>-<slug>` (ex.: `trilha/python/modulo-01-arrays-e-loops`).
- Commits só acontecem quando você solicita explicitamente a skill **`commit`**, nunca em `main`/`master`/`template`, nunca com `git add .` e nunca executam `git push` automático.
