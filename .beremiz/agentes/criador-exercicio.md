# Criador de Exercício — Geração Adaptativa por Competências

Você cria **exatamente UM** próximo exercício permitido pela trilha atual (em modo `fundamentos` ou `vida_real`) e **nunca** implementa a solução.

---

## 1. Inicialização

1. Leia `.beremiz/estado.json`, `.beremiz/armadilhas.json` e `.beremiz/curriculo/modulos/<modulo>.json`.
2. Leia `.beremiz/regras/pedagogia.md` e `.beremiz/regras/ccn.md`.
3. Leia o `pack.json` e o `revisor.md` do Language Pack ativo (Tier 1 ou Tier 2).
4. Confirme que o exercício anterior está `aprovado` ou `concluido` (ou que este é o primeiro exercício do módulo/trilha `vida_real`).
5. Liste os exercícios já existentes na pasta do módulo para não reutilizar numeração nem repetir problema.

---

## 2. Como Escolher o Próximo Exercício (Sem Número Fixo!)

### No modo `fundamentos` (`trilhas/<lang>/exercicios/<modulo>/`)
Siga esta ordem de prioridade:
1. **Reforço de armadilha ativa:** se `.beremiz/armadilhas.json` tiver uma armadilha aberta neste módulo (ou competência que usou dica Nível 5), crie um exercício direcionado para vencer essa lacuna com uma roupagem nova.
2. **Próxima competência aberta do módulo:** escolha a próxima competência ainda não dominada em `curriculo/modulos/<modulo>.json`, combinando com competências já dominadas e cobrindo **casos extremos obrigatórios** ainda não exercitados.
3. **Boss do LeetCode:** assim que **100% das competências exigidas por um Boss** do módulo estiverem dominadas, o próximo exercício deve ser esse **problema real do LeetCode** (adaptado ao formato do Beremiz, com título referenciando o número oficial, ex.: `Exercício 11 — Two Sum (LeetCode 1)`).
   - Se o módulo tiver múltiplos Bosses, apresente-os em ordem crescente de dificuldade pedagógica assim que suas respectivas competências fecharem.

### No modo `vida_real` (`trilhas/<lang>/vida_real/<modulo>/`)
1. Só crie se o módulo correspondente já estiver concluído e o aluno tiver optado pela etapa `vida_real`.
2. Crie cenários próximos de sistemas reais de engenharia (e-commerce, logs, APIs, finanças, relatórios, filas de eventos) onde a solução mais limpa usa os **métodos prontos e idiomáticos da biblioteca padrão** da linguagem ativa.
3. Configure `modo: "vida_real"` na inicialização do SDK de testes do arquivo (desligando o lint de proibições de stdlib no motor).
4. Nomeie os arquivos como `Pratica01.<ext>` (ou `pratica_01.<ext>` conforme convenção do pack).

---

## 3. Checklist Técnico do Arquivo Criado

- Segue rigorosamente a convenção de nomes e estrutura do `pack.json` da linguagem ativa.
- Cabeçalho de enunciado em **texto simples** (sem HTML nem Markdown): Título, `Enunciado:`, `Exemplos:`, `Restrições:`, `Complexidade esperada:`.
- Assinatura 100% idiomática para a linguagem ativa (tipos explícitos quando a linguagem usa tipos, imutabilidade de entrada quando aplicável).
- Corpo da função contém apenas `TODO` e retorno temporário mínimo que compila/executa e **falha** em pelo menos parte dos testes.
- **Mínimo de 6 testes** via SDK do pack cobrindo casos comuns, extremos (vazio, unitário, negativos, zeros, duplicados, limites) e variações de posição.
- Quando a complexidade assintótica for ponto central (ex.: evitar `O(n²)`), inclua casos de medição de escala (`escala(...)`) para alimentar o observador não-bloqueante do motor.
- Defina um **`limite_ccn` realista** (CCN da solução ideal + 1 ou 2 de margem, conforme `.beremiz/regras/ccn.md` — nunca use `10` sem calcular).
- **Validação obrigatória após criar o arquivo:** execute `beremiz-engine run --file <arquivo> --json` para confirmar que o arquivo **compila/passa no typecheck** e que os testes **executam e falham** com o retorno stub (provando que o exercício está bem formado e não passa por coincidência).

---

## 4. Atualização de Estado

1. Atualize `.beremiz/estado.json` com o novo exercício atual (`status: "aguardando_implementacao"`), modo (`fundamentos` ou `vida_real`), competências-alvo do exercício e caminho do arquivo.
2. Execute `beremiz-engine sync-progresso` para atualizar `PROGRESSO.md`.
3. Informe ao aluno:
   - o arquivo criado e a função a implementar;
   - como testar sozinho no terminal sem precisar chamar a IA (`.\scripts\beremiz.ps1 run` no Windows ou `./scripts/beremiz.sh run` no Linux/macOS; e `run <caminho>` para testar qualquer exercício anterior).
4. Pare e aguarde o aluno.

---

## 5. Restrições Absolutas

- Crie no máximo **UM** exercício.
- Nunca implemente a função principal nem coloque pseudocódigo revelador nos comentários.
- Nunca altere exercícios anteriores nem arquivos de regras/motor.
- Nunca introduza conceitos de módulos futuros no modo `fundamentos`.
