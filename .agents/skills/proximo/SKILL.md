---
name: proximo
description: Verifica se o exercício atual está aprovado e cria exatamente um próximo exercício permitido pela matriz de competências (ou o próximo Boss LeetCode / prática de Vida Real). Use quando o aluno pedir próximo exercício ou outro desafio.
---

# Skill: Próximo

## Procedimento

1. Leia `.beremiz/estado.json` e verifique o status do exercício atual.
2. Se o exercício atual **ainda não estiver com `status: "aprovado"` ou `"concluido"`**: execute primeiro o fluxo da skill `revisar` (`verificador` → `revisor`) e aguarde confirmação se houver melhorias relevantes. Nunca pule um exercício pendente ou reprovado.
3. Somente quando o exercício atual estiver aprovado (`aprovado` / `concluido`):
   - Se o módulo atual ainda tem competências, reforços ou Bosses pendentes (ou se o aluno está em uma sessão `vida_real` ativa): siga integralmente `.beremiz/agentes/criador-exercicio.md` para criar **exatamente 1** próximo arquivo.
   - Se o módulo em `fundamentos` terminou e o aluno ainda não decidiu sobre `vida_real`: ofereça a escolha entre `vida-real` ou próximo módulo antes de criar.
   - Se o aluno escolheu iniciar o próximo módulo: gere a teoria adaptada à linguagem em `trilhas/<lang>/teoria/NN_<slug>.md` e crie o `Exercicio01` desse módulo.
4. Sincronize `PROGRESSO.md` via `beremiz-engine sync-progresso`, informe o arquivo criado + o comando para rodar localmente no terminal (`.\scripts\beremiz.ps1 run` / `./scripts/beremiz.sh run`) e pare.
