# Módulo 06 — Pilha e Fila (Python)

> **Enigma de Abertura — O enigma das caixas empilhadas e da fila da fonte**
>
> *"O enigma das caixas empilhadas e da fila da fonte: a ordem em que você guarda decisões pendentes (LIFO ou FIFO) define se o problema se resolve de forma natural."*

Imagine duas cenas cotidianas de uma antiga cidade comercial. Na oficina do escriba, os pergaminhos chegam e são empilhados uns sobre os outros: quando ele precisa revisar uma anotação pendente, pega sempre o pergaminho que está no **topo** — o último que chegou é o primeiro a sair. Na fonte da praça, as pessoas se organizam em linha para encher seus cântaros: quem chegou **primeiro** é atendido primeiro.

Essas duas disciplinas de ordem — **LIFO** (*Last-In, First-Out*, pilha) e **FIFO** (*First-In, First-Out*, fila) — parecem simples à primeira vista, mas destravam uma família inteira de problemas que seriam confusos ou quadráticos com laços comuns: validação de parênteses aninhados, avaliação de expressões, histórico de desfazer, consulta de mínimo em `O(1)`, busca do próximo elemento maior em `O(n)` e controle de janelas de eventos em tempo real.

---

## 1. Pilha (LIFO): o último que entra é o primeiro que sai

Uma **pilha** (*stack*) restringe todas as operações a uma única extremidade: o **topo**.

| Operação | Significado | Em Python (`list`) | Custo |
| --- | --- | --- | --- |
| `push(x)` | Colocar `x` no topo | `pilha.append(x)` | `O(1)` amortizado |
| `pop()` | Remover e devolver o topo | `pilha.pop()` | `O(1)` |
| `peek()` / `top()` | Apenas olhar o topo | `pilha[-1]` | `O(1)` |
| `empty()` | Saber se está vazia | `len(pilha) == 0` ou `not pilha` | `O(1)` |

Em Python, `list` já é uma excelente pilha, porque inserir e remover no **final** da lista custa `O(1)`.

### Regra de ouro da pilha: cheque se está vazia antes de olhar ou remover

Tentar acessar `pilha[-1]` ou chamar `pilha.pop()` em uma lista vazia levanta `IndexError`. Sempre guarde a operação com `if pilha:` (ou `if not pilha:`):

```python
pilha: list[int] = []
pilha.append(10)
pilha.append(20)

if pilha:
    topo = pilha[-1]   # 20 (sem remover)
    removido = pilha.pop()  # 20 (remove e devolve)
```

---

## 2. Fila (FIFO): o primeiro que entra é o primeiro que sai

Uma **fila** (*queue*) entra por uma ponta (**traseira**) e sai pela ponta oposta (**frente**).

| Operação | Significado | Em Python (`collections.deque`) | Custo |
| --- | --- | --- | --- |
| `enqueue(x)` | Entrar no fim da fila | `fila.append(x)` | `O(1)` |
| `dequeue()` | Sair da frente da fila | `fila.popleft()` | `O(1)` |
| `front()` | Olhar quem está na frente | `fila[0]` | `O(1)` |
| `empty()` | Saber se está vazia | `not fila` | `O(1)` |

### A armadilha clássica em Python: nunca use `list.pop(0)` como fila

Remover o índice `0` de uma `list` força o Python a deslocar **todos** os demais elementos uma posição para a esquerda. Uma única chamada custa `O(n)`, e fazer isso em um laço transforma um algoritmo linear em **`O(n²)`**!

```python
from collections import deque

# ERRADO como fila: O(n) por remocao
# lista.pop(0)

# CORRETO: O(1) nas duas pontas
fila: deque[str] = deque()
fila.append("ana")
fila.append("bruno")
atendido = fila.popleft()  # "ana"
```

O `deque` (*double-ended queue*) da biblioteca padrão é implementado como uma lista duplamente encadeada de blocos, garantindo `O(1)` real tanto em `append`/`pop` quanto em `appendleft`/`popleft`.

---

## 3. Os padrões fundamentais do módulo

### 3.1 Pilha para desfazer e navegação

Quando uma operação pode cancelar a decisão imediatamente anterior (como a tecla *Backspace*, o comando *Undo* ou voltar uma pasta com `..`), a pilha guarda o histórico ativo:

- Ação comum → `pilha.append(item)`
- Ação de desfazer → se `pilha` não estiver vazia, `pilha.pop()`

Ao final, o conteúdo da pilha (da base ao topo) representa o estado resultante em ordem cronológica.

### 3.2 Estruturas aninhadas (parênteses, colchetes, chaves, tags)

Em qualquer texto aninhado bem formado, o **último bloco aberto** precisa ser o **primeiro bloco fechado**. Por isso a pilha encaixa perfeitamente:

1. Ao encontrar um símbolo de **abertura** (`(`, `[`, `{`), empilhe-o.
2. Ao encontrar um símbolo de **fechamento** (`)`, `]`, `}`):
   - Se a pilha estiver **vazia** → erro (*fechamento sem abertura*).
   - Se o topo da pilha **não casar** com o fechamento → erro (*ordem cruzada inválida*, como `"([)]"`).
   - Caso contrário, faça `pop()`.
3. Ao terminar de percorrer a entrada, a estrutura só é válida se a pilha terminar **vazia** (senão houve *abertura não fechada*, como `"(("`).

Um dicionário pequeno mapeando cada fechamento à sua abertura correspondente mantém o código limpo e com baixa complexidade ciclomática:

```python
pares = {")": "(", "]": "[", "}": "{"}
```

### 3.3 Avaliação de expressões pós-fixas (RPN)

Na **Notação Polonesa Reversa** (*Reverse Polish Notation*), o operador vem **depois** dos seus dois operandos — não há parênteses nem ambiguidade de precedência:

- Expressão infixa: `(2 + 1) * 3`
- Expressão RPN: `["2", "1", "+", "3", "*"]`

Como avaliar com pilha:
1. Se o token for um número, empilhe-o.
2. Se for um operador binário (`+`, `-`, `*`, `/`), desempilhe **dois** valores:
   - O **primeiro** `pop()` é o operando da **direita** (`b`).
   - O **segundo** `pop()` é o operando da **esquerda** (`a`).
3. Calcule `a op b` e empilhe o resultado.

**Dois cuidados vitais em Python:**
- **Ordem em `-` e `/`:** em `["4", "13", "-"]`, o cálculo é `4 - 13 = -9`, não `13 - 4`. Como `13` entrou depois de `4`, `b = pilha.pop()` pega `13` e `a = pilha.pop()` pega `4`.
- **Divisão truncada em direção a zero:** em Python, `-7 // 2` dá `-4` (arredonda para `-∞`), mas o padrão do LeetCode 150 exige truncar em direção a **zero** (`-7 / 2 -> -3`). Use `int(a / b)`!

### 3.4 Pilha auxiliar para mínimo em `O(1)` (`MinStack`)

Se você guardar apenas os valores em uma pilha, encontrar o mínimo custaria `O(n)` (percorrendo tudo). Mas cada elemento na pilha só sai depois de todos os que chegaram acima dele — portanto, o mínimo abaixo de uma posição **nunca muda** enquanto ela estiver lá!

A técnica é manter uma **segunda pilha sincronizada** (`minimos`) onde o topo guarda sempre o menor valor presente até aquele nível:

- Em `push(val)`:
  - Empilhe `val` na pilha principal.
  - Empilhe `val` em `minimos` se `minimos` estiver vazia ou `val <= minimos[-1]` (ou empilhe sempre `min(val, minimos[-1])`).
- Em `pop()`:
  - Se guardar um mínimo por nível, faça `pop()` nas duas pilhas juntas.
  - Se guardar apenas quando `val <= minimos[-1]`, faça `pop()` em `minimos` quando o valor removido for igual a `minimos[-1]`.

**Armadilha dos duplicados:** se você usar `<` em vez de `<=` na versão condensada e empilhar `[2, 2]`, ao desempilhar o primeiro `2`, o mínimo `2` desapareceria da pilha auxiliar mesmo ainda havendo outro `2` na pilha principal! Por isso use `<=` (ou espelhe 1-para-1).

### 3.5 Pilha monotônica: próximo maior ou menor em `O(n)`

Suponha que, para cada dia `i`, você queira saber qual é o primeiro dia futuro com temperatura maior. A força bruta testa todos os pares futuros em `O(n²)`.

Com uma **pilha monotônica decrescente** (guardando **índices** cujos valores ainda não encontraram resposta):

```python
pilha: list[int] = []  # guarda índices pendentes
resposta = [0] * len(temperaturas)

for i, temp in enumerate(temperaturas):
    while pilha and temperaturas[pilha[-1]] < temp:
        anterior = pilha.pop()
        resposta[anterior] = i - anterior
    pilha.append(i)
```

Por que isso é `O(n)` mesmo tendo um `while` dentro do `for`?
- Cada índice entra na pilha **exatamente uma vez** (`append`).
- Cada índice sai da pilha **no máximo uma vez** (`pop`).
- Logo, o total de iterações do `while` ao longo de **todo** o algoritmo é no máximo `n`. O custo total é `O(n)`!

Guarde a intuição: a pilha segura quem está "esperando alguém maior chegar". Assim que chega um elemento mais alto, ele resolve de uma vez todos os elementos menores presos no topo.

### 3.6 Fila com `deque` para janelas deslizantes de eventos

Quando eventos chegam em ordem crescente de tempo (timestamps) e queremos manter apenas os eventos dentro dos últimos `W` milissegundos:

1. Insira o novo timestamp no fim com `fila.append(t)`.
2. Enquanto `fila` não estiver vazia e `fila[0] < t - W`, remova o mais antigo com `fila.popleft()`.
3. O tamanho `len(fila)` é a contagem exata da janela ativa.

Novamente, cada timestamp entra uma vez e sai no máximo uma vez → **`O(n)` total** (ou `O(1)` amortizado por consulta).

### 3.7 Fila com duas pilhas: custo amortizado `O(1)`

É possível construir uma fila FIFO usando apenas duas pilhas LIFO: `entrada` e `saida`.

- **`enfileirar(x)`:** apenas `entrada.append(x)` — sempre `O(1)`.
- **`desenfileirar()` / `frente()`:**
  - Se `saida` estiver vazia, transfira **todos** os elementos de `entrada` para `saida` (`while entrada: saida.append(entrada.pop())`). Isso inverte a ordem LIFO para FIFO!
  - Agora o elemento mais antigo está no topo de `saida`: basta `saida.pop()` ou `saida[-1]`.

Por que o custo é **`O(1)` amortizado** se a transferência pode mover `k` elementos de uma vez?
Porque cada elemento faz no máximo **3 movimentos** em toda a sua vida: entra em `entrada`, passa uma única vez para `saida` e sai de `saida`. Dividindo `3n` operações por `n` elementos, o custo médio por operação é `O(1)` — nunca transfira de volta para `entrada`!

---

## 4. Complexidade resumida

| Estrutura / Padrão | Operação principal | Tempo | Espaço extra |
| --- | --- | --- | --- |
| Pilha (`list`) | `append`, `pop`, `pilha[-1]` | `O(1)` | `O(n)` |
| Fila (`collections.deque`) | `append`, `popleft`, `fila[0]` | `O(1)` | `O(n)` |
| Fila errada com `list` | `list.pop(0)` | `O(n)` por operação | `O(n)` |
| Validação de aninhamento | Passada única + pilha | `O(n)` | `O(n)` |
| Avaliação RPN | Passada única + pilha | `O(n)` | `O(n)` |
| `MinStack` | `push`, `pop`, `top`, `get_min` | `O(1)` cada | `O(n)` |
| Pilha monotônica | Próximo maior/menor | `O(n)` total | `O(n)` |
| Fila com duas pilhas | `enfileirar`, `desenfileirar`, `frente` | `O(1)` amortizado | `O(n)` |

---

## 5. Armadilhas clássicas

1. **Consultar ou remover de pilha/fila vazia:** sempre verifique `if pilha:` ou `if fila:` antes de `[-1]`, `[0]`, `pop()` ou `popleft()`.
2. **Esquecer de verificar sobra na pilha:** em validação de parênteses, `"(("` passa pelo laço inteiro sem erro, mas a pilha não termina vazia.
3. **Inverter operandos em RPN:** `b = pilha.pop()`, depois `a = pilha.pop()`, e então calcular `a - b` ou `int(a / b)`.
4. **Usar `//` para divisão negativa em RPN:** `-7 // 2 == -4`, enquanto truncar para zero exige `int(-7 / 2) == -3`.
5. **Usar `list.pop(0)` como fila:** transforma um algoritmo `O(n)` em `O(n²)`.
6. **Errar duplicados no `MinStack`:** usar `<` em vez de `<=` ao registrar mínimos remove o mínimo cedo demais.
7. **Comparar `<` vs `<=` na pilha monotônica:** se o enunciado pede "estritamente maior", desempilhe enquanto `topo < atual` (não `<=`).

---

## 6. Próximo passo

1. Comece pelo **Exercício 01** em `trilhas/python/exercicios/06_pilha_e_fila/exercicio_01.py`.
2. Valide cada solução com `.\scripts\beremiz.ps1 run` e avance até vencer os quatro Bosses do módulo (`#20`, `#155`, `#150` e `#739`).
3. Ao concluir o módulo, explore a etapa **Vida Real** em `trilhas/python/teoria/vida_real/06_pilha_e_fila.md` para praticar `deque`, `heapq` e normalização de caminhos com a biblioteca padrão.
