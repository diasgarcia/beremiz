---
name: progresso
description: Exibe o estado detalhado da trilha ativa e de outras trilhas do aluno (módulo atual, competências dominadas vs pendentes, Bosses LeetCode vencidos, práticas Vida Real e consistência com o disco) sem alterar arquivos. Use quando o aluno perguntar seu progresso ou status.
---

# Skill: Progresso

## Procedimento

1. Leia `.beremiz/estado.json`, `.beremiz/armadilhas.json` e `.beremiz/curriculo/roadmap.json`.
2. Execute `beremiz-engine status --json` para conferir consistência entre `estado.json`, arquivos no disco e branch Git atual.
3. Apresente um resumo objetivo contendo:
   - Trilha ativa (linguagem e tier) e eventuais outras trilhas iniciadas (modo poliglota).
   - Módulo atual, modo (`fundamentos` ou `vida_real`), exercício atual e status.
   - Mapa de competências do módulo atual (concluídas vs pendentes) e Bosses LeetCode (vencidos vs pendentes).
   - Total de exercícios concluídos no módulo, práticas de Vida Real concluídas e módulos fechados no roadmap.
   - Armadilhas ativas em reforço (se houver).
   - Próximo passo permitido.
4. Se houver inconsistência entre `estado.json` e o disco (ou branch incorreta), reporte claramente sem alterar arquivos automaticamente.
