# Skills e dicas progressivas

O Beremiz usa o padrão aberto **`AGENTS.md` + `.agents/skills/`**, compatível nativamente com OpenCode, Antigravity, Claude Code, Codex, Cursor e GitHub Copilot — sem duplicar regras proprietárias.

## Os 5 papéis canônicos (`.beremiz/agentes/`)

| Papel | Responsabilidade | Edita código do aluno? |
| --- | --- | --- |
| `beremiz` | Orquestrador principal, onboarding, teoria, ritmo e prova de mesa | Nunca implementa solução |
| `verificador` | Execução 100% objetiva via `beremiz-engine run --json` | Não |
| `revisor` | Correção lógica, idioma da linguagem, clean code, complexidade e armadilhas | Não |
| `criador-exercicio` | Cria exatamente 1 próximo exercício (fundamentos ou Vida Real) | Cria apenas o novo stub + testes |
| `guardiao-git` | Único autorizado a criar commits explícitos na branch correta | Não |

## Todas as 14 skills (`.agents/skills/`)

Você pode acionar qualquer skill pelo nome ou em linguagem natural equivalente.

### Ciclo principal

| Skill | Quando usar |
| --- | --- |
| `continuar` | Iniciar o onboarding (escolha de linguagem) ou descobrir exatamente o próximo passo permitido |
| `validar` | Rodar compilação, testes, CCN e lint pedagógico via motor sem revisar estilo nem avançar |
| `revisar` | Executar `verificador` + `revisor`, receber pontos fortes/melhorias e decidir entre refinar ou avançar |
| `proximo` | Confirmar aprovação do exercício atual e criar exatamente 1 próximo desafio |
| `analisar` | Explicar em detalhe métricas de CCN, restrições AST e observação empírica de escala Big-O |
| `progresso` | Exibir competências dominadas vs. pendentes, Bosses vencidos, Vida Real e consistência com o disco |

### Aprendizado ativo e revisão

| Skill | Quando usar |
| --- | --- |
| `dica` | Receber ajuda progressiva (níveis 1 a 5) sem spoiler prematuro |
| `simular` | Conduzir prova de mesa guiada passo a passo em uma entrada pequena antes ou durante o código |
| `quiz-do-modulo` | Responder perguntas conceituais (uma por vez) sobre o conteúdo já estudado |
| `retrospectiva-do-modulo` | Gerar balanço baseado estritamente em evidências ao encerrar um módulo |
| `leetcode` | Conectar suas competências dominadas a problemas reais do LeetCode (`easy`, `medium`, `hard`) |

### Expansão e versionamento

| Skill | Quando usar |
| --- | --- |
| `vida-real` | Ativar ou continuar a etapa opcional pós-módulo liberando métodos prontos da biblioteca padrão |
| `poliglota` | Abrir nova trilha em outra linguagem, alternar a trilha ativa ou refazer Bosses em outro idioma |
| `commit` | Validar branch da trilha/módulo e criar no máximo 1 commit explícito via `guardiao-git` |

## Escala unificada de dicas (níveis 1 a 5)

Definida em `.beremiz/regras/dicas.md`, garante que o agente nunca entregue a resposta antes da hora:

| Nível | O que o Beremiz entrega | Quando é liberado |
| :-: | --- | --- |
| **1** | Pergunta curta de raciocínio ou caso extremo que você deixou passar | Padrão no primeiro pedido de ajuda |
| **2** | Indicação do conceito/invariante ou micro-simulação manual | Se o nível 1 não destravar |
| **3** | Passos gerais em linguagem natural, sem código | Após nova tentativa |
| **4** | Pseudocódigo parcial com lacunas para você completar | Quando a estrutura ainda está travada |
| **5** | Solução explicada linha a linha | Somente após tentativas e dicas anteriores + pedido explícito; registra reforço em `armadilhas.json` antes do Boss |
