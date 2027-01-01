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
2. Antes da primeira prática (`Pratica01` / `pratica_01`) do módulo, garanta que `trilhas/<lang>/teoria/vida_real/<modulo>.md` foi criado (somente nesta etapa — nunca durante `fundamentos`) com o guia de comandos/métodos prontos da linguagem ativa e seus custos Big-O reais.
3. Crie cenários próximos de sistemas reais de engenharia (e-commerce, logs, APIs, finanças, relatórios, filas de eventos) onde a solução mais limpa usa os **métodos prontos e idiomáticos da biblioteca padrão** da linguagem ativa.
4. Configure `modo: "vida_real"` na inicialização do SDK de testes do arquivo (desligando o lint de proibições de stdlib no motor).
5. Nomeie os arquivos como `Pratica01.<ext>` (ou `pratica_01.<ext>` conforme convenção do pack).

---

## 3. Separação Obrigatória: Arquivo do Aluno vs Arquivo de Testes

Todo exercício é composto por **dois arquivos paralelos** para manter o arquivo do aluno completamente limpo (e evitar falsos positivos do lint AST sobre código de teste):

1. **Arquivo de solução (editado pelo aluno):** contém **apenas** o cabeçalho de enunciado em texto simples, os imports/headers estritamente necessários para os tipos da assinatura, a assinatura da função/método, o comentário `TODO` e o retorno temporário mínimo. **Não** inclua chamadas ao SDK (`iniciar`, `resultado`, `escala`, `finalizar`) nem `main()` neste arquivo.
   - `fundamentos`: `trilhas/<lang>/exercicios/<modulo>/<arquivo_exercicio>` (Java: `trilhas/java/src/main/java/exercicios/<modulo>/ExercicioNN.java`)
   - `vida_real`: `trilhas/<lang>/vida_real/<modulo>/<arquivo_vida_real>` (Java: `trilhas/java/src/main/java/vida_real/<modulo>/PraticaNN.java`)
2. **Arquivo de testes (gerenciado pelo Beremiz):** fica na pasta paralela de testes, importa/inclui a função do aluno e executa os casos de teste e medições de escala via SDK do pack.
   - **Python:** `trilhas/python/testes/<modulo>/test_exercicio_NN.py` (ou `testes/vida_real/<modulo>/test_pratica_NN.py`) — usa `from beremiz_sdk import carregar_solucao, iniciar, resultado, escala, finalizar` e `sol = carregar_solucao("exercicios/<modulo>/exercicio_NN.py")` (com `arquivo_fonte="exercicios/<modulo>/exercicio_NN.py"`).
   - **TypeScript / JavaScript:** `trilhas/<lang>/testes/<modulo>/ExercicioNN.test.<ext>` (ou `testes/vida_real/<modulo>/PraticaNN.test.<ext>`) — importa a função exportada (`export function ...`) do arquivo de solução e o SDK de `../../src/util/index.<ext>` (ou `../../../src/util/index.<ext>` em `vida_real`).
   - **Java:** `trilhas/java/src/test/java/exercicios/<modulo>/ExercicioNNTest.java` (mesmo `package` da solução) — chama os métodos de `ExercicioNN` dentro de `public static void main(String[] args)` usando `util.Testar`.
   - **C++:** `trilhas/cpp/testes/<modulo>/test_exercicio_NN.cpp` (ou `testes/vida_real/<modulo>/test_pratica_NN.cpp`) — inclui `#include "beremiz_sdk.hpp"` e `#include "exercicios/<modulo>/exercicio_NN.cpp"` e define `int main()`.
   - **Tier 2 (Universal):** siga o mesmo padrão de pasta paralela `testes/<modulo>/` sempre que a linguagem suportar import/include; se a linguagem exigir arquivo único (ex.: script AWK), o motor mantém retrocompatibilidade automática.

---

## 4. Checklist Técnico dos Arquivos Criados

- Segue rigorosamente a convenção de nomes e estrutura do `pack.json` da linguagem ativa (`arquivo_exercicio` / `arquivo_teste` ou `arquivo_vida_real` / `arquivo_teste_vida_real`).
- Cabeçalho de enunciado no arquivo de solução em **texto simples** (sem HTML nem Markdown): Título, `Enunciado:`, `Exemplos:`, `Restrições:`, `Complexidade esperada:`.
- Assinatura 100% idiomática para a linguagem ativa (tipos explícitos quando a linguagem usa tipos, `export` em TS/JS, `#pragma once` em C++, imutabilidade de entrada quando aplicável).
- Corpo da função contém apenas `TODO` e retorno temporário mínimo que compila/executa e **falha** em pelo menos parte dos testes.
- **Mínimo de 6 testes** no arquivo de testes via SDK do pack cobrindo casos comuns, extremos (vazio, unitário, negativos, zeros, duplicados, limites) e variações de posição.
- **Auditoria obrigatória dos oráculos (sem chutar contas de cabeça):** antes de encerrar, confira matematicamente cada par `(entrada, esperado)` dos casos de teste e da seção `Exemplos:` do enunciado, além de garantir que o nome de cada caso descreve de fato a entrada usada (ex.: um caso chamado `"soma zero"` deve realmente somar `0`). Sempre que houver aritmética, acumulação, combinações, matrizes, prefix sums, árvores ou grafos, valide os valores esperados com um cálculo rápido efêmero no terminal (ex.: `python -c ...` ou `node -e ...`) **sem** gravar nenhuma solução em arquivos do workspace.
- Quando a complexidade assintótica for ponto central (ex.: evitar `O(n²)`), inclua casos de medição de escala (`escala(...)`) para alimentar o observador não-bloqueante do motor:
  - Se a função modificar a entrada in-place, passe uma cópia dentro do callback de `escala` porque o SDK executa warm-up + mediana de 3.
  - Para evitar *Dead Code Elimination* em compiladores/JITs (especialmente C++ `-O2`, Java e Node), retorne o valor dentro do callback (`[&]() { return fn(entrada); }` em C++, `() => fn(entrada)` em TS/JS) ou consuma-o com `Testar.consumir(fn(entrada))` em Java (ou `beremiz::nao_otimizar(entrada)` para funções `void` em C++).
- Defina um **`limite_ccn` realista** (CCN da solução ideal + 1 ou 2 de margem, conforme `.beremiz/regras/ccn.md` — nunca use `10` sem calcular).
- **Validação obrigatória após criar os arquivos:** execute `beremiz-engine run <arquivo_solucao> --json` para confirmar que o motor pareia automaticamente o teste, **compila/passa no typecheck** e que os testes **executam e falham** com o retorno stub (provando que o exercício está bem formado e não passa por coincidência).

---

## 5. Atualização de Estado

1. Atualize `.beremiz/estado.json` com o novo exercício atual (`status: "aguardando_implementacao"`), modo (`fundamentos` ou `vida_real`), competências-alvo, `arquivo` (caminho da solução do aluno) e `arquivo_teste` (caminho do arquivo de testes paralelo).
2. Execute `beremiz-engine sync-progresso` para atualizar `PROGRESSO.md`.
3. Informe ao aluno:
   - o arquivo de solução criado (limpo, só enunciado e função) e a função a implementar (mencionando o caminho do arquivo de teste apenas como referência);
   - como testar sozinho no terminal sem precisar chamar a IA (`.\scripts\beremiz.ps1 run` no Windows ou `./scripts/beremiz.sh run` no Linux/macOS; e `run <caminho_do_exercicio>` para testar qualquer exercício anterior).
4. Pare e aguarde o aluno.

---

## 6. Restrições Absolutas

- Crie no máximo **UM** exercício.
- Nunca implemente a função principal nem coloque pseudocódigo revelador nos comentários.
- Nunca altere exercícios anteriores nem arquivos de regras/motor.
- Nunca introduza conceitos de módulos futuros no modo `fundamentos`.
