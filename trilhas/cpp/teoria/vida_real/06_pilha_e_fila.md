# Vida Real — Módulo 06: Pilha, Fila e Filas de Prioridade em C++20

Com as restrições de biblioteca padrão liberadas, o objetivo nesta etapa é aplicar os adaptadores e contêineres da STL do **C++20** em cenários reais de sistemas: histórico de edição (*undo/redo*), parsers de marcação e escalonadores de tarefas.

---

## 1. Contêineres e adaptadores da STL C++20

### 1.1 `std::stack<T, Container>` e `std::vector<T>`
- `std::stack<T>` usa `std::deque<T>` por padrão, mas aceita `std::stack<T, std::vector<T>>` quando você quer memória contígua e menor overhead de alocação.
- Quando precisa inspecionar o histórico ou limpar tudo rapidamente (como `redo_stack.clear()` ao fazer uma nova edição), usar `std::vector<T>` diretamente como pilha é idiomático e expressivo.

### 1.2 `std::queue<T>` e `std::deque<T>`
- `std::queue<T>` modela filas FIFO puras (`push`, `pop`, `front`, `back`).
- `std::deque<T>` permite inserção e remoção em **ambas as pontas** em O(1) amortizado — essencial para filas com trabalho roubado (*work-stealing*), janelas monotônicas e buffers de eventos.

### 1.3 `std::priority_queue<T, Container, Compare>` (`<queue>`)
Quando a ordem de atendimento depende de **prioridade** em vez de apenas ordem de chegada, a STL oferece uma fila de prioridade baseada em **heap binário** sobre `std::vector<T>`:

```cpp
#include <queue>
#include <vector>

struct Job {
    std::string id;
    int prioridade;
    int ordem_chegada;
};

struct ComparadorJob {
    // Retorna true se 'a' tem MENOR prioridade que 'b' (vai mais para o fundo do heap)
    bool operator()(const Job& a, const Job& b) const {
        if (a.prioridade != b.prioridade) {
            return a.prioridade < b.prioridade; // maior prioridade no topo
        }
        return a.ordem_chegada > b.ordem_chegada; // menor ordem_chegada (FIFO) no topo
    }
};

std::priority_queue<Job, std::vector<Job>, ComparadorJob> fila;
```

> **Atenção à convenção do comparador em `std::priority_queue`:** por padrão, `std::priority_queue` é um **max-heap** usando `std::less<T>`. O elemento considerado "menor" pelo comparador afunda, e o "maior" sobe ao `top()`. Por isso, para desempatar em ordem FIFO (menor `ordem_chegada` primeiro), retornamos `a.ordem_chegada > b.ordem_chegada`.

---

## 2. Tabela de custos Big-O na STL

| Estrutura | Inserção | Remoção | Consulta ao topo/frente | Espaço extra |
| --- | --- | --- | --- | --- |
| `std::vector` (como pilha) | `push_back` O(1) amortizado | `pop_back` O(1) | `back` O(1) | O(n) contíguo |
| `std::stack` (sobre `deque`) | `push` O(1) | `pop` O(1) | `top` O(1) | O(n) em blocos |
| `std::queue` / `std::deque` | `push_back` O(1) | `pop_front` O(1) | `front` / `back` O(1) | O(n) em blocos |
| `std::priority_queue` | `push` O(log n) | `pop` O(log n) | `top` O(1) | O(n) contíguo |

---

## 3. Armadilhas comuns no mundo real

1. **Esquecer de limpar a pilha de `redo`:** em qualquer editor, executar uma nova ação após um `undo` invalida o futuro alternativo — a pilha de `redo` deve ser esvaziada imediatamente.
2. **Inverter o comparador da `std::priority_queue`:** o comparador responde "o primeiro argumento tem **menos** prioridade que o segundo?", o oposto intuitivo de `std::sort`.
3. **Empates instáveis em heaps:** um heap binário não preserva ordem de inserção automaticamente em caso de empate de prioridade. Para garantir desempate FIFO determinístico, inclua um contador monotônico `ordem_chegada`.
4. **Acessar referência após `pop()`:** `const auto& topo = fila.top(); fila.pop();` deixa `topo` como referência pendente (*dangling reference*)! Copie ou mova o valor **antes** de chamar `pop()`.

---

## 4. Práticas deste módulo

1. **Prática 01 — Histórico de Undo e Redo de Editor (`pratica_01.cpp`):** usa duas pilhas para gerenciar edições, desfazer e refazer sem perda de estado.
2. **Prática 02 — Validador de Tags XML/HTML Simplificado (`pratica_02.cpp`):** usa `std::stack<std::string>` e `std::string_view` para validar abertura, fechamento, aninhamento e tags auto-fechadas.
3. **Prática 03 — Agendador de Jobs por Prioridade com Desempate FIFO (`pratica_03.cpp`):** usa `std::priority_queue` com comparador customizado determinístico.
