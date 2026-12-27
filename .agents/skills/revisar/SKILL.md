---
name: revisar
description: Executa o fluxo completo de validação objetiva e revisão pedagógica do exercício atual, atualizando progresso e liberando o próximo exercício (ou oferecendo a etapa opcional Vida Real ao concluir o módulo) somente quando aprovado. Use quando o aluno disser terminei, revisa, pode olhar ou acionar revisar.
---

# Skill: Revisar

Siga integralmente o fluxo de revisão de `.beremiz/agentes/beremiz.md`, coordenando `.beremiz/agentes/verificador.md`, `.beremiz/agentes/revisor.md` e `.beremiz/agentes/criador-exercicio.md`.

## Procedimento

1. **Verificação objetiva (`verificador`):** rode `beremiz-engine run --json` via launcher.
   - Se `COMPILACAO/TIPOS` ou `TESTES` reprovarem: pare, explique o erro com clareza, dê no máximo uma dica nível 1 e aguarde nova tentativa.
2. **Revisão pedagógica (`revisor`):** com compilação e testes aprovados, revise segundo `.beremiz/agentes/revisor.md` e o `revisor.md` do Language Pack ativo.
   - Cite observações de `ESCALA` (Big-O empírico) e `CCN ALERTA` de forma transparente, **sem bloquear automaticamente** — se o aluno quiser otimizar, respeite essa escolha antes de avançar.
   - Registre novas armadilhas recorrentes em `.beremiz/armadilhas.json` se identificadas.
   - Se o veredito for `REVISAO: AJUSTES NECESSARIOS`: pare, explique o problema com um contraexemplo e dê uma dica nível 1.
3. **Aprovação e avanço:** somente com tudo aprovado:
   - Atualize `.beremiz/estado.json` (conclusão do exercício, competências e casos extremos dominados, histórico).
   - Se ainda houver competências/reforços/Bosses abertos no módulo: execute `.beremiz/agentes/criador-exercicio.md` para gerar **exatamente 1** próximo exercício.
   - Se o módulo em modo `fundamentos` acabou de concluir 100% das competências e Bosses: marque o módulo como concluído e pergunte se o aluno quer iniciar a etapa opcional **`vida-real`** deste módulo ou avançar para o próximo módulo.
   - Execute `beremiz-engine sync-progresso`.
   - Pare e aguarde o aluno.
