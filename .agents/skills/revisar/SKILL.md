---
name: revisar
description: Executa a validação objetiva e a revisão pedagógica do exercício atual, apresenta acertos e sugestões de melhoria e pergunta se o aluno deseja refinar o código ou avançar para o próximo exercício — nunca criando o próximo automaticamente. Use quando o aluno disser terminei, revisa, pode olhar ou acionar revisar.
---

# Skill: Revisar

Siga integralmente o fluxo de revisão de `.beremiz/agentes/beremiz.md`, coordenando `.beremiz/agentes/verificador.md` e `.beremiz/agentes/revisor.md`.

## Procedimento

1. **Verificação objetiva (`verificador`):** rode `beremiz-engine run --json` via launcher.
   - Se `COMPILACAO/TIPOS` ou `TESTES` reprovarem: pare, explique o erro com clareza, dê no máximo uma dica nível 1 e aguarde nova tentativa.
2. **Revisão pedagógica (`revisor`):** com compilação e testes aprovados, revise segundo `.beremiz/agentes/revisor.md` e o `revisor.md` do Language Pack ativo.
   - Cite observações de `ESCALA` (Big-O empírico) e `CCN ALERTA` de forma transparente, **sem bloquear automaticamente**.
   - Registre novas armadilhas recorrentes em `.beremiz/armadilhas.json` se identificadas.
   - Se o veredito for `REVISAO: AJUSTES NECESSARIOS`: pare, explique o problema com um contraexemplo e dê uma dica nível 1.
3. **Aprovação (sem criar o próximo exercício automaticamente):**
   - Somente com `COMPILACAO/TIPOS: APROVADA`, `TESTES: APROVADOS` e `REVISAO: APROVADA`:
     - Atualize `.beremiz/estado.json` marcando o exercício atual com `status: "aprovado"` (mantendo `exercicio_atual` apontando para ele para o aluno poder refinar e rodar `beremiz run` quantas vezes quiser!), marque as competências/casos extremos dominados e registre ou atualize a entrada correspondente no `historico` (sem duplicar em caso de re-revisão).
     - Execute `beremiz-engine sync-progresso`.
     - Mostre os acertos, complexidade e sugestões concretas de melhoria/clean code.
     - **NÃO crie o próximo exercício ainda.** Pergunte claramente:
       - Se o módulo ainda tiver competências ou Bosses pendentes: *"Exercício aprovado! Quer refinar algum desses pontos aqui (e rodar `revisar` novamente) ou tudo pronto para seguirmos para o próximo (`proximo`)?"*
       - Se o módulo acabou de ser concluído (100% competências + Bosses): marque o módulo como concluído e pergunte se o aluno quer refinar este exercício, praticar a etapa opcional **`vida-real`** deste módulo ou avançar para o próximo módulo.
     - Pare e aguarde a decisão do aluno.
