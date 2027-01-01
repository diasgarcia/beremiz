# Módulo 06 — Pilha e Fila (C++20)

> **Enigma de Abertura**
> *O enigma das caixas empilhadas e da fila da fonte: a ordem em que você guarda decisões pendentes (LIFO ou FIFO) define se o problema se resolve de forma natural.*

---

## 1. A ideia central

Muitos algoritmos precisam guardar informações **temporariamente pendentes** enquanto avançam pela entrada. A diferença fundamental está na **política de saída**:

- **Pilha (Stack — LIFO: *Last-In, First-Out*):** o último elemento que entrou é o primeiro a sair. Ideal para aninhamento (parênteses, chamadas de função, desfazer ações) e para "esperar" o próximo elemento maior/menor.
- **Fila (Queue — FIFO: *First-In, First-Out*):** o primeiro elemento que entrou é o primeiro a sair. Ideal para ordem de chegada, janelas temporais em streaming e busca em largura (BFS).

---

## 2. Como C++20 modela Pilha e Fila

Na STL, `std::stack` e `std::queue` são **adaptadores de contêineres** — eles restringem a interface de um contêiner subjacente (por padrão, `std::deque<T>`) para expor apenas as operações de pilha ou fila.

| Estrutura | Cabeçalho | Contêiner padrão | Operações principais (O(1)) |
| --- | --- | --- | --- |
| `std::stack<T>` | `<stack>` | `std::deque<T>` | `push`, `emplace`, `pop`, `top`, `empty`, `size` |
| `std::vector<T>` como pilha | `<vector>` | contíguo na memória | `push_back`, `pop_back`, `back`, `empty`, `size` |
| `std::queue<T>` | `<queue>` | `std::deque<T>` | `push`, `emplace`, `pop`, `front`, `back`, `empty`, `size` |
| `std::deque<T>` | `<deque>` | blocos contíguos | `push_back`, `pop_back`, `push_front`, `pop_front`, `front`, `back` |

### 2.1 `std::vector<T>` (e `std::string`) como pilha

Em C++, `std::vector<T>` (e `std::string` para caracteres) é frequentemente preferido a `std::stack<T>` por dois motivos práticos:
1. **Localidade de cache:** todos os elementos ficam em memória contígua.
2. **Construção direta do resultado:** ao usar `std::string pilha;` para simular *backspace* ou remover duplicatas adjacentes, a própria pilha já é a resposta final sem precisar inverter nada!

### 2.2 Por que `pop()` em C++ retorna `void`?

Quem vem de Python ou Java costuma estranhar que `pilha.pop()` e `fila.pop()` **não devolvem** o elemento removido:

```cpp
// Em C++, primeiro lê, depois remove:
if (!pilha.empty()) {
    int valor = pilha.top();
    pilha.pop();
}
```

Isso é uma decisão de design deliberada do C++ para garantir **segurança forte contra exceções (*strong exception safety*)**: se `pop()` removesse o elemento e, logo em seguida, o construtor de cópia do tipo `T` lançasse uma exceção ao tentar retorná-lo por valor, o elemento teria sido perdido para sempre. Separando `top()`/`front()` de `pop()`, a remoção só ocorre depois que você já leu ou moveu o valor com segurança.

> **Regra obrigatória:** chamar `top()`, `front()`, `back()` ou `pop()` em uma pilha/fila vazia é **comportamento indefinido (UB)** em C++! Sempre valide `!estrutura.empty()` antes.

### 2.3 Por que nunca usar `std::vector::erase(v.begin())` como fila

Remover o primeiro elemento de um `std::vector` desloca todos os `n - 1` elementos restantes uma posição para a esquerda (**O(n)**). Fazer isso em um loop de `n` elementos transforma um algoritmo linear em **O(n²)**. Para filas reais em O(1), use `std::queue<T>` ou `std::deque<T>`.

---

## 3. Os padrões algorítmicos do módulo

### 3.1 Estruturas aninhadas (`pilha_estruturas_aninhadas`)
Ao encontrar uma abertura (`(`, `[`, `{`), empilhe. Ao encontrar um fechamento, a pilha não pode estar vazia e o topo precisa casar exatamente com o fechamento. Ao final da entrada, **a pilha precisa estar vazia** (senão sobrou abertura sem fechar).

### 3.2 Avaliação de expressões pós-fixas — RPN (`pilha_avaliacao_expressoes`)
Em Notação Polonesa Reversa (`"2", "1", "+", "3", "*"`), não existem parênteses:
- Número → empilhe.
- Operador (`+`, `-`, `*`, `/`) → desempilhe **dois** operandos e empilhe o resultado.

> **Armadilha clássica:** o **primeiro** `pop` é o operando da **direita** (`b`) e o **segundo** `pop` é o da **esquerda** (`a`). Em `-` e `/`, a ordem importa: calcule `a - b` e `a / b`, nunca o contrário!

### 3.3 Pilha auxiliar sincronizada para mínimo em O(1) (`pilha_auxiliar_min_o1`)
Para responder `get_min()` em **O(1)** junto com `push`, `pop` e `top`:
- Mantenha uma pilha principal de valores e uma pilha auxiliar `minimos_` que armazena o menor valor até aquele nível (ou empilhe em `minimos_` sempre que `valor <= minimos_.top()`).
- Atenção aos **valores duplicados no mínimo**: use `<=` (não `<`), pois se o mínimo `2` entrou duas vezes e um deles sair no `pop()`, o outro `2` ainda continua sendo o mínimo!

### 3.4 Pilha monotônica (`pilha_monotonica`)
Uma pilha monotônica mantém elementos (ou seus **índices**) em ordem estritamente crescente ou decrescente da base até o topo.

Para encontrar o **próximo elemento maior à direita** (como em *Daily Temperatures*):
- Guarde na pilha os **índices** ainda sem resposta, mantendo as temperaturas em ordem decrescente (ou não crescente).
- Quando chega um dia `i` com temperatura maior que `temperaturas[pilha.back()]`, esse dia `i` resolve imediatamente todos os índices no topo menores que ele (`while (!pilha.empty() && temperaturas[i] > temperaturas[pilha.back()])`).

**Por que é O(n) mesmo com `while` dentro de `for`?**
Cada índice entra na pilha **exatamente 1 vez** e sai da pilha **no máximo 1 vez**. Logo, o total de operações `push` + `pop` em toda a execução é no máximo `2n` → **O(n)**.

### 3.5 Fila implementada com duas pilhas (`fila_com_pilhas`)
Com duas pilhas `entrada_` e `saida_`:
- `enfileirar(x)`: apenas `entrada_.push(x)` — **O(1)**.
- `frente()` / `desenfileirar()`: se `saida_` estiver vazia, transfira todos os elementos de `entrada_` para `saida_` (isso inverte a ordem LIFO duas vezes, virando FIFO!). Depois opere no topo de `saida_`.
- Cada elemento é empilhado em `entrada_` (1x), movido para `saida_` (no máximo 1x) e removido de `saida_` (1x) → **O(1) amortizado** por operação!

---

## 4. Casos extremos obrigatórios do módulo

- **entrada vazia**: string/vetor vazio deve retornar resposta neutra sem acessar `top()`/`front()`.
- **fechamento sem abertura**: ex. `")"` ou `"]"` logo de cara com pilha vazia.
- **abertura não fechada**: ex. `"((("` onde todos os pares intermediários passam mas a pilha termina não vazia.
- **ordem cruzada inválida**: ex. `"([)]"` — contagem bate, mas o aninhamento é inválido.
- **sequência estritamente crescente ou decrescente**: testa o pior caso de esvaziamento ou retenção da pilha monotônica e da `MinStack`.
- **valores duplicados no mínimo**: `push(2), push(2), pop(), get_min()` deve continuar devolvendo `2`.
- **operação em estrutura vazia**: `pop()` ou `desenfileirar()` em pilha/fila vazia sem causar crash ou UB.

---

## 5. Complexidade esperada

| Operação / Padrão | Tempo | Espaço extra |
| --- | --- | --- |
| `push`, `pop`, `top` / `front` em pilha ou fila | O(1) | O(n) |
| Validação de parênteses / RPN | O(n) | O(n) |
| `MinStack` (`push`, `pop`, `top`, `get_min`) | O(1) por operação | O(n) |
| Pilha monotônica (próximo maior / temperaturas) | O(n) amortizado | O(n) |
| Fila com duas pilhas (`enfileirar`, `desenfileirar`, `frente`) | O(1) amortizado | O(n) |

---

## 6. Armadilhas comuns em C++20

1. **Chamar `top()`/`front()`/`pop()` sem testar `!empty()`** → comportamento indefinido (crash imediato).
2. **Inverter operandos em RPN** (`b - a` ou `b / a` em vez de `a - b` e `a / b`).
3. **Usar `<` em vez de `<=` na `MinStack`** ao lidar com mínimos repetidos.
4. **Esquecer de checar `pilha.empty()` ao final** na validação de parênteses/tags.
5. **Simular fila com `std::vector::erase(begin())`** → degrada para O(n²).
6. **Usar `int` em expressões RPN intermediárias** quando multiplicações podem estourar 32 bits → prefira `long long`.

---

## 7. Como testar seu código

No Windows (PowerShell), a partir da raiz do workspace:

```powershell
.\scripts\beremiz.ps1 run trilhas/cpp/exercicios/06_pilha_e_fila/exercicio_01.cpp
```

No Linux/macOS:

```bash
./scripts/beremiz.sh run trilhas/cpp/exercicios/06_pilha_e_fila/exercicio_01.cpp
```

---

## 8. Mapa do módulo

**Competências (7):** pilha LIFO básica · estruturas aninhadas · avaliação de expressões · pilha auxiliar com mínimo em O(1) · pilha monotônica · fila FIFO e deque · fila com duas pilhas.

**Bosses LeetCode:**
- #20 — Valid Parentheses (Easy)
- #155 — Min Stack (Medium)
- #150 — Evaluate Reverse Polish Notation (Medium)
- #739 — Daily Temperatures (Medium)

**Etapa opcional pós-módulo:** Vida Real — undo/redo de editor, validação de tags XML/HTML e agendador de jobs com `std::priority_queue`.

---

> *"Empilhe o que espera retorno imediato; enfileire o que aguarda a própria vez. Quando a ordem certa governa o estoque, o algoritmo escreve a si mesmo."* — Beremiz
