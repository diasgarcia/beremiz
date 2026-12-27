---
name: quiz-do-modulo
description: Aplica um quiz interativo (uma pergunta por vez) sobre os conceitos já estudados de um módulo na trilha ativa do Beremiz, sem revelar soluções de exercícios pendentes nem alterar arquivos. Use quando o aluno pedir quiz, perguntas conceituais ou revisão ativa.
---

# Skill: Quiz do Módulo

Praticar conceitos já apresentados na trilha com perguntas curtas, progressivas e fundamentadas nos arquivos do repositório.

## Preparação

1. Leia `AGENTS.md` e `.beremiz/estado.json`.
2. Identifique os módulos iniciados e concluídos na trilha ativa.
3. Leia o currículo do módulo (`.beremiz/curriculo/modulos/`) e a teoria gerada em `trilhas/<lang>/teoria/`. Na ausência de módulo explícito, use o módulo atual (ou o último concluído se o atual ainda não tiver teoria).
4. Não edite arquivos, não execute operações Git, não atualize progresso nem crie exercícios.

## Condução

- Faça **exatamente uma nova pergunta** por resposta.
- Aceite níveis `fácil`, `médio` e `desafio` (padrão: começar em `fácil` e ajustar dinamicamente).
- Varie entre conceito, rastreamento mental, escolha de estrutura, casos extremos e complexidade Big-O.
- Cobre apenas conceitos já apresentados na teoria ou praticados em exercícios concluídos.
- Nunca transforme o quiz em solução guiada do exercício pendente: troque o contexto/exemplo se houver risco de spoiler.
- Ao receber a resposta do aluno: avalie objetivamente em poucas frases, esclareça a lacuna (se houver) e formule a próxima pergunta.
- Quando o aluno pedir para encerrar, entregue um resumo curto de acertos e pontos a revisar.

## Formato

```text
Quiz — <módulo> (<linguagem>) — <nível>
Pergunta <número>: <uma única pergunta>
```
