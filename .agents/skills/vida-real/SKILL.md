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

1. Leia `.beremiz/estado.json`, `.beremiz/curriculo/modulos/<modulo>.json`, `pack.json` e o `revisor.md` do Language Pack ativo.
2. Se o aluno não especificou qual módulo, use o módulo concluído mais recente.
3. **Teoria de Vida Real sob demanda (`trilhas/<lang>/teoria/vida_real/<modulo>.md`):**
   - **Nunca** crie `teoria/vida_real/` durante o modo `fundamentos`; gere o arquivo apenas agora, ao entrar na etapa `vida_real` de um módulo concluído.
   - Se `trilhas/<lang>/teoria/vida_real/<modulo>.md` ainda não existir, crie-o antes da `Pratica01` (adaptado 100% à linguagem ativa), contendo:
     1. **Mapa Fundamentos → Biblioteca Padrão:** conectando cada competência manual dominada no módulo aos métodos/recursos prontos equivalentes da linguagem (ex.: `sum`/`min`/`max`/`any`/`all`/`enumerate`/`zip`/comprehensions/`itertools.accumulate` em Python; `map`/`filter`/`reduce`/`some`/`every`/`toReversed` em TS/JS; `Stream`/`Collectors`/`Arrays` em Java; `<algorithm>`/`<numeric>`/`ranges` em C++20).
     2. **Exemplos curtos e idiomáticos** de uso dos comandos/métodos (sem antecipar nem entregar a solução dos exercícios de `vida_real`).
     3. **Tabela de complexidade real (`Big-O`) por baixo dos panos** (tempo e espaço extra de cada método pronto).
     4. **Armadilhas clássicas da biblioteca padrão e quando manter o laço manual** (ex.: `min([])` sem `default`, cópias `O(n)` ocultas, múltiplas métricas em passagem única).
4. Acione `.beremiz/agentes/criador-exercicio.md` em `modo: "vida_real"`, criando **exatamente 1** exercício realista em `trilhas/<lang>/vida_real/<modulo>/Pratica01.<ext>` (ou `pratica_01.<ext>` conforme convenção do pack, com os testes na pasta paralela `testes/vida_real/<modulo>/` ou `src/test/java/` e `modo: "vida_real"` configurado no SDK de testes, desligando o lint de proibições de stdlib no `beremiz-engine`).
5. Atualize `.beremiz/estado.json`, execute `beremiz-engine sync-progresso` e informe ao aluno tanto o arquivo de teoria em `trilhas/<lang>/teoria/vida_real/<modulo>.md` quanto o arquivo da prática criada.
6. A qualquer momento, se o aluno disser que já praticou o suficiente em `vida_real` e quer ir para o próximo módulo, encerre a etapa `vida_real` sem bloqueios e libere o módulo seguinte.
