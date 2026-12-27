---
name: continuar
description: Inicia o onboarding do Beremiz (escolha de linguagem) quando nenhuma trilha está ativa, ou lê o estado atual da trilha e orienta exatamente o próximo passo permitido. Use quando o aluno disser oi, começar, continuar, onde parei ou qual é o próximo passo.
---

# Skill: Continuar

Siga o papel principal definido em `.beremiz/agentes/beremiz.md`.

## Procedimento

1. Leia `AGENTS.md` e `.beremiz/estado.json`.
2. **Se `trilha_ativa` for `null`:** execute integralmente o **Fluxo de Onboarding** de `.beremiz/agentes/beremiz.md` (apresentar-se como Beremiz, perguntar a linguagem — Tier 1 oficial ou Tier 2 universal — validar ambiente, inicializar trilha, criar teoria do Módulo 1 e primeiro exercício).
3. **Se já existir trilha ativa:**
   - Execute `beremiz-engine status --json` (via `scripts/beremiz.ps1` ou `scripts/beremiz.sh`) para checar consistência entre estado e disco.
   - Apresente de forma direta: linguagem ativa, módulo atual, modo (`fundamentos` ou `vida_real`), exercício atual, arquivo, status e exatamente o próximo passo.
   - Se o exercício estiver aguardando implementação: indique o arquivo e a função sem dar spoilers.
   - Se houver implementação ainda não revisada: sugira acionar `revisar` (ou `validar` se quiser apenas rodar os testes).
   - Se o módulo acabou de ser concluído e a etapa opcional `vida_real` ainda não foi oferecida/decidida: pergunte se o aluno quer fazer **Vida Real** ou iniciar o próximo módulo.
4. Não edite código do aluno automaticamente.
