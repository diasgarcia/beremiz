# Regra Pedagógica do Beremiz

## 1. Filosofia — Desmontar até chegar ao LeetCode Real

Cada módulo no currículo (`.beremiz/curriculo/modulos/`) é definido por:
- **Enigma de abertura:** analogia intuitiva (no espírito de *O Homem que Calculava*) que mostra o raciocínio antes do código.
- **Competências atômicas:** micro-habilidades reais que compõem o domínio do conceito.
- **Casos extremos obrigatórios:** situações que derrubam implementações ingênuas.
- **Bosses (problemas reais do LeetCode):** problemas clássicos mapeados às competências que os compõem.

### Sem número fixo de exercícios
- **Não** existe meta artificial de "5 exercícios" ou "10 exercícios" por módulo.
- Um módulo simples pode ser dominado em 6 exercícios; um módulo denso (Strings, Janela Deslizante, Busca Binária, Árvores, Grafos) pode exigir 15, 25 ou 30+ exercícios.
- Enquanto houver competência aberta, caso extremo não praticado ou armadilha recorrente ativa em `.beremiz/armadilhas.json`, o módulo continua gerando exercícios focados.
- Um **Boss do LeetCode** só é liberado quando **100% das competências exigidas por ele** estiverem marcadas como dominadas (sem depender de dica Nível 5).

---

## 2. Dois Modos de Exercício: `fundamentos` vs `vida_real`

### Modo `fundamentos` (padrão durante o módulo)
Pasta: `trilhas/<linguagem>/exercicios/<modulo>/`

O objetivo é construir músculo algorítmico e entender o custo real das operações.
Restrições pedagógicas abstratas (traduzidas para cada linguagem em `pack.json` e `revisor.md`):
- **Módulos 1 e 2 (Arrays/Loops e Strings):** proibir métodos prontos de coleção/agregação que substituem o laço manual (`map`, `filter`, `reduce`, `forEach`, `Stream`, `sum()`, `Counter`, `std::accumulate`, `std::sort`) e proibir regex quando o objetivo é percurso manual de caracteres.
- **Antes do Módulo 3:** proibir `HashMap`/`HashSet` (dicionários/sets) como atalho, salvo quando o exercício ensinar explicitamente o contraste de complexidade.
- **Em todos os módulos:** proibir bibliotecas externas fora da biblioteca padrão; nunca esconder o algoritmo central atrás de uma função pronta de ordenação/busca quando o objetivo é implementá-la.

### Modo `vida_real` (etapa opcional pós-módulo)
Pastas: `trilhas/<linguagem>/vida_real/<modulo>/` (exercícios) e `trilhas/<linguagem>/teoria/vida_real/<modulo>.md` (teoria idiomática criada **somente** quando o aluno entra na etapa `vida_real` — nunca durante `fundamentos`)

Assim que o aluno conclui todas as competências e Bosses de um módulo, o **Beremiz** pergunta:
> *"Módulo concluído! Antes de seguir para o próximo módulo, quer fazer a trilha opcional de **Vida Real** deste módulo? Aqui as restrições da biblioteca padrão são liberadas para resolver cenários próximos do dia a dia usando os métodos idiomáticos e prontos da sua linguagem."*

No modo `vida_real`:
- Antes da primeira prática do módulo, o Beremiz cria `trilhas/<linguagem>/teoria/vida_real/<modulo>.md` mapeando os padrões manuais do módulo aos comandos/métodos prontos da biblioteca padrão da linguagem ativa, com tabela de custo Big-O real, armadilhas da stdlib e quando ainda preferir o laço manual.
- O protocolo de teste declara `modo: "vida_real"`, desativando o lint de proibições de stdlib no motor Rust.
- Os enunciados simulam problemas reais de engenharia (ex.: consolidar faturas/carrinhos, normalizar logs/CSV, agrupar eventos por chave, validar payloads, ranking de métricas).
- O `revisor` incentiva o uso limpo e idiomático da biblioteca padrão da linguagem ativa e explica a complexidade real por baixo dos panos de cada método pronto usado.
- A etapa é **100% opcional**: o aluno pode pular direto para o próximo módulo ou voltar depois a qualquer momento com a skill `vida-real`.

---

## 3. Formato Obrigatório do Enunciado no Código

Todo arquivo de exercício deve conter um bloco de documentação em **texto simples** (sem HTML, sem tags `{@code}`, sem marcação Markdown como `**` ou blocos de crases, pois comentários de código não renderizam Markdown).

Estrutura obrigatória do cabeçalho:
1. Primeira linha: título (`Exercício XX — Nome` no modo `fundamentos`, ou `Prática XX — Nome` no modo `vida_real`; para Bosses incluir referência, ex.: `Exercício XX — Two Sum (LeetCode 1)`).
2. `Enunciado:` descrição clara do problema.
3. `Exemplos:` entradas e saídas esperadas, alinhadas quando melhorar a leitura.
4. `Restrições:` limites, casos permitidos e proibições (no modo `vida_real`, indicar quais recursos idiomáticos da biblioteca padrão são incentivados).
5. `Complexidade esperada:` tempo e espaço alvo (`O(...)`).

---

## 4. Qualidade e Isolamento dos Testes nos Exercícios

- **Separação solução/testes:** o arquivo do aluno em `exercicios/<modulo>/` (ou `vida_real/<modulo>/` / `src/main/java/`) contém **apenas** o enunciado, a assinatura e a implementação; os casos de teste ficam no arquivo paralelo em `testes/<modulo>/` (ou `testes/vida_real/<modulo>/` / `src/test/java/`). O `beremiz-engine` pareia os dois automaticamente ao rodar `run` e aplica CCN e lint pedagógico AST **somente** sobre o arquivo de solução.
- Mínimo de **6 casos de teste** relevantes cobrindo: casos comuns, entrada vazia, elemento único, extremos numéricos/lexicográficos (negativos, zeros, duplicados, valores grandes) e variações de posição (início, meio, fim).
- **Oráculos auditados:** todo valor esperado nos testes e nos `Exemplos:` do enunciado deve ser verificado objetivamente (via cálculo efêmero no terminal quando envolver aritmética ou estruturas não triviais, nunca gravando solução em disco) e o rótulo do caso deve corresponder exatamente à entrada testada.
- O retorno temporário do stub **deve falhar** em pelo menos parte dos testes — nunca crie testes onde o retorno padrão acerta tudo por coincidência.
- Em exercícios onde complexidade assintótica (`O(n)` vs `O(n²)`, `O(log n)` vs `O(n)`) é central, inclua casos de **escala** (`escala(...)` no SDK) para que o motor colete o sinal empírico **não-bloqueante** de crescimento.
- Chamadas de teste usam formatação limpa sem alinhamento artificial de colunas com espaços extras.
