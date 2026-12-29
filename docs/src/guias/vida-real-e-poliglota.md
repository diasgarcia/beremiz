# Etapa Vida Real e modo poliglota

Depois de dominar os fundamentos sem atalhos, o Beremiz oferece duas extensões opcionais: praticar com os recursos prontos da linguagem (**Vida Real**) e expandir para outras linguagens no mesmo repositório (**Modo Poliglota**).

## Etapa opcional: Vida Real

Durante o módulo (`modo: "fundamentos"`), o lint AST bloqueia funções e estruturas que escondem o algoritmo (como `sum`, `sorted`, `Counter`, `Stream`, `reduce`, `std::sort` ou `bisect`). O objetivo é internalizar o custo real de cada operação.

Ao concluir 100% das competências e Bosses de um módulo, o Beremiz pergunta se você deseja fazer a etapa **Vida Real**:

### 1. Teoria sob demanda (`teoria/vida_real/<modulo>.md`)

Antes da primeira prática de Vida Real do módulo, o Beremiz gera um guia idiomático em `trilhas/<lang>/teoria/vida_real/<modulo>.md`:

- **Nunca é criado durante os fundamentos** (para não dar spoiler das ferramentas bloqueadas).
- Mapeia cada padrão manual que você construiu para o método/estrutura pronta da biblioteca padrão.
- Inclui tabela de **custos Big-O reais** (tempo e espaço) e armadilhas clássicas (ex.: `list.pop(0)` ser `O(n)` vs. `deque.popleft()` ser `O(1)` em Python).

### 2. Práticas de engenharia (`modo: "vida_real"`)

- Os arquivos ficam isolados em `trilhas/<lang>/vida_real/<modulo>/` com suítes paralelas em `trilhas/<lang>/testes/vida_real/<modulo>/` (ou `src/test/java/` em Java).
- O evento inicial do SDK envia `"modo": "vida_real"`, **desligando automaticamente o lint de proibições da stdlib** no motor Rust.
- Os cenários simulam problemas reais de engenharia: carrinhos de compra, parsing de logs/CSV, rate limiter, reconciliação de pagamentos, grafos de dependências de pacotes.
- O `revisor` incentiva código idiomático e explica a complexidade real de cada chamada da biblioteca padrão.

<div class="beremiz-callout beremiz-callout-ok">
  <strong>100% opcional e retomável</strong>
  <p>Você pode pular a etapa Vida Real e seguir direto para o próximo módulo — ou voltar depois a qualquer módulo concluído acionando a skill <code>vida-real</code>.</p>
</div>

---

## Modo poliglota (`trilhas/<linguagem>/`)

Cada linguagem vive isolada na sua própria pasta dentro de `trilhas/` e mantém seu progresso separado dentro de `.beremiz/estado.json`.

Com a skill **`poliglota`**, você pode:

- **Abrir uma nova linguagem** sem perder nada da trilha anterior (`trilhas/python/`, `trilhas/java/`, `trilhas/cpp/`, `trilhas/go/`...).
- **Alternar a `trilha_ativa`** em `.beremiz/estado.json` a qualquer momento.
- **Revisitar apenas os Bosses do LeetCode** de módulos já vencidos em outra linguagem para validar que você dominou o algoritmo, e não apenas a sintaxe de um idioma.
