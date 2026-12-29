# Ciclo de estudo e revisões

O fluxo diário do Beremiz separa **execução objetiva**, **revisão pedagógica** e **avanço de exercício**. Você mantém controle total sobre quando refinar uma solução e quando seguir adiante.

## Fluxo passo a passo

```text
1. Leia a teoria do módulo em trilhas/<lang>/teoria/
2. Implemente apenas a função pendente no arquivo de solução
3. Rode `beremiz run` no terminal quantas vezes quiser
4. Se travar, peça `dica` (níveis 1–5) ou `simular` (prova de mesa)
5. Com os testes verdes, acione `revisar`
6. Escolha: refinar o código (e rodar `revisar` de novo) ou avançar com `proximo`
7. Quando quiser salvar seu progresso no Git, peça `commit`
```

## Separação entre solução e testes

Cada exercício é gerado em dois arquivos paralelos para manter seu foco apenas no algoritmo e impedir falsos positivos do lint pedagógico sobre o código de teste:

| Linguagem | Arquivo que você edita | Suíte de testes pareada |
| --- | --- | --- |
| Python / C++ / TS / JS | `trilhas/<lang>/exercicios/<modulo>/...` | `trilhas/<lang>/testes/<modulo>/...` |
| Python / C++ / TS / JS (Vida Real) | `trilhas/<lang>/vida_real/<modulo>/...` | `trilhas/<lang>/testes/vida_real/<modulo>/...` |
| Java | `trilhas/java/src/main/java/...` | `trilhas/java/src/test/java/.../*Test.java` |

Quando você executa `beremiz run`, o motor descobre o par automaticamente via `.beremiz/estado.json` ou convenção de caminho, executa compilação e testes sobre o arquivo de testes e mede **CCN** e **lint AST** exclusivamente no seu arquivo de solução.

## Diferença entre `validar`, `revisar` e `proximo`

| Ação | O que faz | Atualiza `estado.json`? | Cria novo exercício? |
| --- | --- | :-: | :-: |
| `validar` (ou `beremiz run`) | Compila, roda testes, mede CCN, lint AST e escala | Não | Não |
| `revisar` | Executa `verificador` + `revisor`, dá feedback e pergunta se quer refinar ou avançar | Sim (se aprovado) | **Não** |
| `proximo` | Verifica aprovação do atual e gera exatamente 1 próximo exercício | Sim | **Sim** |

<div class="beremiz-callout beremiz-callout-info">
  <strong>Refinamento sem pressa</strong>
  <p>Se o <code>revisor</code> apontar uma melhoria de clareza, CCN ou complexidade, você pode editar o código, rodar <code>beremiz run</code> e chamar <code>revisar</code> novamente — o Beremiz reavalia sem duplicar o registro da competência e só cria o próximo exercício quando você pedir <code>proximo</code>.</p>
</div>

## Como ler a tabela de validação

- **`TESTE` (`PASS` / `FAIL`):** cada caso comum e extremo definido no harness. Se algum teste com saída longa falhar, o motor exibe o valor completo na seção `Detalhes de falhas com saida longa` logo abaixo da tabela.
- **`RESUMO` (`PASS` / `FAIL`):** exige 100% dos testes aprovados **e** encerramento limpo da suíte (`fim`). Se uma exceção interromper o teste no meio, o resumo marca `FAIL` e exibe o stack trace.
- **`REGRA` (`BLOQUEIO`):** aparece em `modo: "fundamentos"` quando a solução usa um método proibido pelo módulo (detectado via AST).
- **`CCN` (`OK` / `ALERTA` / `SKIP`):** Complexidade Ciclomática medida por `tree-sitter` ou fallback heurístico. `ALERTA` é informativo e nunca reprova automaticamente.
- **`ESCALA` (`INFO`):** observação empírica de crescimento Big-O usando aquecimento (*warm-up*) + mediana de 3 execuções, exibindo tempo real em `µs`, `ms` ou `s`. **Nunca bloqueia aprovação.**
