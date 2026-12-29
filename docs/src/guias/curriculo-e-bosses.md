# Currículo, Bosses e reforço

Em vez de impor uma cota artificial de exercícios por tema, o currículo do Beremiz funciona como um **mapa de competências e casos extremos** que culmina em problemas reais do LeetCode.

## Matriz de competências sem número fixo

Cada arquivo em `.beremiz/curriculo/modulos/NN_<nome>.json` especifica quatro elementos:

- **Enigma de abertura:** analogia intuitiva (no espírito de *O Homem que Calculava*) apresentada antes do código.
- **Competências atômicas:** micro-habilidades reais necessárias para dominar o assunto.
- **Casos extremos obrigatórios:** entradas que costumam derrubar soluções ingênuas (vazio, unitário, negativos, zeros, duplicados, overflow, limites de índice).
- **Bosses (LeetCode real):** problemas clássicos mapeados exatamente às competências que exigem.

Um módulo enxuto pode exigir 9 exercícios; um módulo mais denso pode levar 15, 20 ou mais. O número emerge do domínio real das competências.

## Reforço adaptativo (`armadilhas.json`)

Quando o `revisor` detecta um padrão recorrente de erro — por exemplo, *off-by-one*, esquecer lista vazia ou mutar a entrada recebida — ou quando você solicita a dica Nível 5, o Beremiz registra a ocorrência em `.beremiz/armadilhas.json`.

Antes de liberar o próximo Boss, o `criador-exercicio` consulta `armadilhas.json` e prioriza um exercício com novo contexto que exercita exatamente a lacuna registrada.

## Liberação objetiva dos Bosses LeetCode

Um problema do LeetCode só entra na fila quando **100% das competências exigidas por ele** estão marcadas como dominadas em `.beremiz/estado.json`.

Exemplo no **Módulo 03 — HashMap e HashSet**:

1. Pertinência em `O(1)` com conjunto + detecção de duplicados → desbloqueia **#217 Contains Duplicate**.
2. Contagem de frequência genérica → desbloqueia **#242 Valid Anagram**.
3. Complemento em passagem única + proteção contra reutilizar o mesmo índice → desbloqueia **#1 Two Sum**.
4. Agrupamento por chave canônica → desbloqueia **#49 Group Anagrams**.
5. Prefix sum + tabela de frequências → desbloqueia **#560 Subarray Sum Equals K**.

## Retenção e balanço de módulo

Ao terminar um módulo, você pode combinar três skills opcionais:

- **`quiz-do-modulo`:** perguntas conceituais (uma por vez) para verificar retenção sem código.
- **`retrospectiva-do-modulo`:** relatório baseado estritamente em evidências (competências dominadas, Bosses vencidos, armadilhas superadas e complexidades praticadas).
- **`leetcode`:** recomendações extras filtradas por `easy`, `medium` ou `hard` compatíveis apenas com o que você já dominou.

Veja a lista completa dos 11 módulos e dos 46 Bosses em [Roadmap dos 11 módulos](../referencia/roadmap.md).
