# Currículo, Bosses e Vida Real

Em vez de impor uma cota artificial de exercícios por tópico, o currículo do Beremiz funciona como um **mapa de competências e casos extremos** que culmina em problemas reais do LeetCode e em uma etapa opcional de prática idiomática.

## Sem número fixo de exercícios

Cada arquivo em `.beremiz/curriculo/modulos/NN_<nome>.json` define:

- **Enigma de abertura:** analogia intuitiva (no espírito de *O Homem que Calculava*) apresentada antes do código.
- **Competências atômicas:** micro-habilidades reais necessárias para dominar o conceito.
- **Casos extremos obrigatórios:** entradas que costumam derrubar soluções ingênuas (vazio, unitário, negativos, zeros, duplicados, overflow, limites de índice).
- **Bosses (LeetCode real):** problemas clássicos mapeados exatamente às competências que exigem.

Um módulo enxuto pode exigir 6 a 10 exercícios; um módulo denso pode levar 20 ou 30+. O número real emerge do domínio das competências.

## Reforço adaptativo (`armadilhas.json`)

Quando o papel `revisor` identifica um padrão de erro recorrente (por exemplo, *off-by-one*, esquecer array vazio ou mutar a entrada) — ou quando você solicita a solução explicada (dica Nível 5) — o Beremiz registra a ocorrência em `.beremiz/armadilhas.json`.

Na hora de gerar o próximo exercício, o `criador-exercicio` prioriza exercícios que testam exatamente aquela lacuna com um novo contexto antes de liberar o Boss.

## Liberação dos Bosses LeetCode

Um problema real do LeetCode só entra na fila quando **100% das competências exigidas por ele** estão marcadas como dominadas em `.beremiz/estado.json`.

Exemplo no Módulo 3 (*HashMap e HashSet*):

1. Pertinência em `O(1)` com conjunto + detecção de duplicados → desbloqueia **#217 Contains Duplicate**.
2. Contagem de frequência genérica → desbloqueia **#242 Valid Anagram**.
3. Complemento em passagem única + proteção contra reutilizar o mesmo índice → desbloqueia **#1 Two Sum**.
4. Agrupamento por chave canônica → desbloqueia **#49 Group Anagrams**.

## Etapa opcional: Vida Real (`trilhas/<lang>/vida_real/`)

Durante o módulo (`modo: "fundamentos"`), o Beremiz proíbe métodos prontos que escondem o algoritmo (como `reduce`, `Stream`, `sum()`, `std::sort` ou regex nos módulos iniciais). O objetivo é entender o custo real por baixo dos panos.

Assim que você conclui 100% das competências e Bosses de um módulo, o Beremiz pergunta se você quer fazer a **etapa opcional de Vida Real**:

- Antes da primeira prática do módulo, o Beremiz gera um guia idiomático em `trilhas/<linguagem>/teoria/vida_real/<modulo>.md` (criado apenas ao entrar nessa etapa, nunca durante os fundamentos), mapeando os padrões manuais às funções/métodos prontos da biblioteca padrão da linguagem, com tabela de custo Big-O real e armadilhas clássicas.
- Os exercícios ficam isolados em `trilhas/<linguagem>/vida_real/<modulo>/` (com testes paralelos em `testes/vida_real/<modulo>/` ou `src/test/java/`).
- O SDK passa `modo: "vida_real"` no evento inicial, **desligando o lint de proibições da biblioteca padrão** no motor Rust.
- Os problemas simulam cenários reais de engenharia (carrinhos de compra, logs/CSV, rate limiter, reconciliação de pagamentos, dependências de pacotes).
- O `revisor` incentiva o uso idiomático da stdlib da sua linguagem e explica a complexidade real de cada método pronto utilizado.

A etapa é 100% opcional: você pode avançar direto para o próximo módulo ou voltar depois com a skill **`vida-real`**.
