---
name: retrospectiva-do-modulo
description: Produz uma retrospectiva baseada estritamente em evidências de um módulo concluído na trilha ativa do Beremiz (competências dominadas, Bosses vencidos, armadilhas superadas, complexidades praticadas e prontidão para avançar), sem alterar arquivos. Use quando o aluno pedir retrospectiva, balanço ou revisão final de um módulo.
---

# Skill: Retrospectiva do Módulo

Consolidar o aprendizado de um módulo e tornar visíveis lacunas reais usando **somente evidências observáveis** do repositório.

## Preparação

1. Leia `AGENTS.md`, `.beremiz/estado.json`, `.beremiz/armadilhas.json` e o currículo do módulo solicitado (`.beremiz/curriculo/modulos/`).
2. Se nenhum módulo for informado, selecione o módulo concluído mais recente na trilha ativa.
3. Leia os exercícios concluídos do módulo (em `trilhas/<lang>/exercicios/<modulo>/` e, se houver, `trilhas/<lang>/vida_real/<modulo>/`).
4. Não edite arquivos, não atualize progresso, não crie exercícios e não execute operações Git mutáveis.

## Critério de Disponibilidade

- Retrospectiva completa apenas para módulos marcados como concluídos em `.beremiz/estado.json`.
- Se o módulo estiver em andamento, informe que a retrospectiva final ainda não está disponível e indique o próximo passo — produza retrospectiva **parcial** apenas se o aluno pedir explicitamente, rotulando-a como parcial.

## Formato Baseado em Evidências

Não invente notas, datas, tentativas ou níveis de domínio. Distinga fato observado de recomendação pedagógica:

1. **Módulo, linguagem e situação considerada** (fundamentos, Bosses LeetCode e etapa opcional Vida Real).
2. **Competências consolidadas** (com evidência concreta dos exercícios concluídos).
3. **Padrões de complexidade (tempo/espaço e CCN)** efetivamente praticados.
4. **Armadilhas enfrentadas ou ainda abertas** (com base em `armadilhas.json` e revisão).
5. **Prontidão para o próximo módulo** (ou sugestão de reforço/Vida Real).
6. **Duas ou três perguntas de autoavaliação** (sem respostas prontas).
