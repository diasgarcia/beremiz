---
name: vida-real
description: Ativa ou conduz a etapa opcional pós-módulo de Exemplos da Vida Real (em trilhas/<linguagem>/vida_real/<modulo>/), onde as proibições de biblioteca padrão são liberadas para o aluno praticar métodos prontos e idiomáticos em cenários reais de engenharia. Use quando o aluno concluir um módulo e aceitar praticar vida real, ou pedir exemplos práticos da vida real de um módulo concluído.
---

# Skill: Vida Real (Prática Idiomática Pós-Módulo)

Esta etapa é **100% opcional** e complementa a base algorítmica construída no modo `fundamentos`.

## Critério de Elegibilidade

- Disponível apenas para módulos marcados como **concluídos** em `.beremiz/estado.json` (todas as competências e Bosses aprovados).
- Se o aluno pedir `vida-real` para um módulo ainda em andamento, explique gentilmente que primeiro fechamos o raciocínio por baixo dos panos (para que ele entenda o custo real do que a biblioteca faz) e aponte o próximo passo atual.

## Procedimento

1. Leia `.beremiz/estado.json`, `.beremiz/curriculo/modulos/<modulo>.json` e o `revisor.md` do Language Pack ativo.
2. Se o aluno não especificou qual módulo, use o módulo concluído mais recente.
3. Antes do primeiro exercício de `vida_real` daquele módulo, apresente um guia breve (10–15 linhas) mostrando **quais ferramentas prontas da biblioteca padrão da linguagem ativa** resolvem os padrões daquele módulo e qual a complexidade real (`Big-O`) de cada uma (ex.: `map`/`filter`/`reduce` em TS/JS, `Stream`/Collections em Java, `sum`/`Counter`/comprehensions em Python, `<algorithm>`/`ranges` em C++).
4. Acione `.beremiz/agentes/criador-exercicio.md` em `modo: "vida_real"`, criando **exatamente 1** exercício realista em `trilhas/<lang>/vida_real/<modulo>/Pratica01.<ext>` (ou numeração seguinte) com `modo: "vida_real"` configurado no SDK de testes (desligando o lint de proibições de stdlib no `beremiz-engine`).
5. Atualize `.beremiz/estado.json` e execute `beremiz-engine sync-progresso`.
6. A qualquer momento, se o aluno disser que já praticou o suficiente em `vida_real` e quer ir para o próximo módulo, encerre a etapa `vida_real` sem bloqueios e libere o módulo seguinte.
