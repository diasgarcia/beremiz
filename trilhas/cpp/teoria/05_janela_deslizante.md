# Módulo 05 — Janela Deslizante (C++20)

> **Enigma de Abertura**
> *O enigma da moldura móvel: em vez de recalcular toda uma faixa do zero a cada passo, basta somar quem entra pela direita e subtrair quem sai pela esquerda.*

---

## 1. A ideia central

Muitos problemas sobre arrays e strings perguntam algo sobre **trechos contíguos** (subarrays ou substrings): maior soma de `k` elementos seguidos, menor trecho que atinge uma soma alvo, maior substring sem caracteres repetidos.

A solução ingênua testa todos os pares `(inicio, fim)` e recalcula a métrica do zero a cada passo — custando **O(n²)** ou até **O(n³)**.

A técnica de **Janela Deslizante** (*Sliding Window*) mantém um intervalo contíguo `[esquerda, direita]` e **atualiza o estado incrementalmente** quando a moldura anda:

- Quando `direita` avança 1 posição, **um elemento entra** na janela.
- Quando `esquerda` avança 1 posição, **um elemento sai** da janela.

Como cada elemento entra uma única vez e sai no máximo uma vez, o algoritmo inteiro roda em **O(n)**.

---

## 2. Os dois grandes padrões de janela

### 2.1 Janela de tamanho fixo (`k`)

Quando o enunciado fixa o comprimento `k` da janela:

1. Valide os limites (`k <= 0` ou `k > n`).
2. Monte o estado inicial com os primeiros `k` elementos (`0` até `k - 1`).
3. Deslize `direita` de `k` até `n - 1`:
   - adicione `v[direita]`;
   - remova `v[direita - k]`;
   - atualize a resposta.

```cpp
long long soma_janela = 0;
for (int i = 0; i < k; ++i) {
    soma_janela += valores[i];
}
long long melhor = soma_janela;

for (int direita = k; direita < n; ++direita) {
    soma_janela += valores[direita];
    soma_janela -= valores[direita - k];
    if (soma_janela > melhor) {
        melhor = soma_janela;
    }
}
```

Custo: **O(n)** em tempo e **O(1)** em espaço extra — independente do valor de `k`.

### 2.2 Janela de tamanho variável com invariante

Quando o tamanho da janela varia (ex.: "maior trecho com no máximo `k` distintos" ou "menor trecho com soma >= alvo"):

1. Defina a **invariante** da janela (o que precisa ser verdade sobre `[esquerda, direita]`).
2. Expanda `direita` passo a passo no `for`, incorporando `v[direita]` ao estado da janela.
3. Use um `while` para encolher `esquerda` enquanto a invariante estiver violada (em problemas de **maximização**) ou enquanto a condição alvo ainda estiver satisfeita (em problemas de **minimização**).
4. Atualize a melhor resposta no momento em que a janela é válida.

```cpp
// Maximização: encolhe enquanto a invariante estiver QUEBRADA
int esquerda = 0;
int melhor = 0;
for (int direita = 0; direita < n; ++direita) {
    // 1. incorpora v[direita] ao estado da janela
    while (/* invariante violada */) {
        // 2. remove v[esquerda] do estado da janela
        ++esquerda;
    }
    // 3. agora [esquerda, direita] é válida
    melhor = std::max(melhor, direita - esquerda + 1);
}
```

```cpp
// Minimização: encolhe enquanto a condição alvo continuar ATENDIDA
int esquerda = 0;
int menor = n + 1;
for (int direita = 0; direita < n; ++direita) {
    // 1. incorpora v[direita] ao estado da janela
    while (/* condição alvo satisfeita */) {
        menor = std::min(menor, direita - esquerda + 1);
        // 2. remove v[esquerda] do estado da janela
        ++esquerda;
    }
}
```

> **Atenção:** o truque da soma com encolhimento depende de **monotonicidade** (por exemplo, todos os números serem não negativos). Se houver números negativos, encolher pela esquerda pode **aumentar** a soma em vez de diminuir — nesse caso, a janela deslizante simples não se aplica e usa-se soma de prefixo com hash.

---

## 3. Prova de complexidade O(n) amortizado

Um erro comum ao ver um `while` dentro de um `for` é achar que a complexidade virou **O(n²)**. Não virou.

Observe o movimento dos dois ponteiros ao longo de toda a execução:
- `direita` começa em `0` e avança de `1` em `1` até `n - 1`: exatamente **n** avanços.
- `esquerda` começa em `0` e **nunca retrocede** (`++esquerda`), sempre respeitando `esquerda <= direita + 1`: no máximo **n** avanços no total, somando todas as iterações do `for`.

Se cada atualização do estado (inserir ou remover um elemento) custar **O(1)**, o trabalho total é proporcional a no máximo `2n` operações — portanto **O(n)** amortizado.

---

## 4. Tabela ASCII `[256]` vs `std::unordered_map` em C++20

Em problemas de strings com janela deslizante, você frequentemente precisa contar frequências ou registrar a última posição de cada caractere. Em C++20, há duas escolhas principais:

| Abordagem | Quando usar | Tempo por operação | Memória |
| --- | --- | --- | --- |
| `std::array<int, 26>` | Apenas letras fixas (`'a'..'z'` ou `'A'..'Z'`) | O(1) exato (acesso direto em cache L1) | 104 bytes na stack |
| `std::array<int, 256>` | Qualquer byte ASCII (letras, dígitos, espaços, símbolos) | O(1) exato, sem alocação dinâmica | 1 KB na stack |
| `std::unordered_map<char, int>` ou `<int, int>` | Alfabeto arbitrário ou valores inteiros grandes | O(1) amortizado (hash + buckets) | Alocação no heap |

### Cuidado essencial com `char` com sinal em C++

Em muitas plataformas (inclusive Windows/x86_64 com `g++`), `char` é **com sinal** (`-128` a `127`). Usar `freq[c]` diretamente pode gerar índice negativo se houver bytes acima de `127`. Sempre converta:

```cpp
std::array<int, 256> freq{};
const auto idx = static_cast<unsigned char>(texto[direita]);
++freq[idx];
```

E, ao armazenar a última posição de cada caractere:

```cpp
std::array<int, 256> ultima_pos;
ultima_pos.fill(-1);
```

---

## 5. As competências do módulo (mapa de estudo)

1. **`janela_tamanho_fixo`**: manter soma ou métrica de janela fixa de tamanho `k` em O(n), somando quem entra e subtraindo quem sai.
2. **`janela_variavel_encolhimento`**: expandir `direita` e encolher `esquerda` com `while` até restaurar a invariante.
3. **`janela_sem_duplicados`**: garantir unicidade dentro da janela com `std::array<int, 256>` de última posição ou conjunto de presença.
4. **`janela_menor_comprimento_alvo`**: minimizar o comprimento da janela que atinge uma soma ou condição alvo.
5. **`janela_frequencia_e_substituicoes`**: combinar mapa/array de frequências com um orçamento de até `k` substituições ou elementos distintos.
6. **`janela_anagrama_ou_cobertura`**: comparar exigências de frequência contra a janela atual em O(1) por passo usando contador de pendências/coincidências.

---

## 6. Casos extremos obrigatórios do módulo

Teste mentalmente todo algoritmo de janela deslizante nestes cenários:

- **entrada vazia** (`n == 0`): não acesse índices antes de validar.
- **`k` maior que o tamanho** (`k > n` ou `k <= 0`): janela fixa impossível deve retornar sentinela clara (`0` ou vetor vazio).
- **`k` igual a `1` ou `n`**: bordas extremas de janela mínima e janela que cobre toda a entrada.
- **todos os caracteres/valores iguais**: testes de duplicados, substituições e anagramas repetidos.
- **todos os caracteres únicos**: janela cresce até o fim sem nunca encolher.
- **nenhuma janela válida**: retornar `0` (ou lista vazia) em vez de devolver a sentinela interna `n + 1` ou `INT_MAX`.
- **resposta encostada no final**: garante que a atualização do melhor resultado acontece também no último passo do laço.

---

## 7. Complexidade esperada

| Padrão | Tempo | Espaço extra |
| --- | --- | --- |
| Janela fixa de tamanho `k` (soma/média) | O(n) | O(1) |
| Janela variável sobre números positivos | O(n) | O(1) |
| Janela com frequência em alfabeto fixo (`26` ou `256`) | O(n) | O(1) |
| Janela com frequência em alfabeto arbitrário (`unordered_map`) | O(n) amortizado | O(min(n, alfabeto)) |

---

## 8. Armadilhas comuns em C++20

1. **Underflow de `std::size_t`:** `v.size() - k` quando `k > v.size()` dá a volta para um número gigante. Valide `k > static_cast<int>(v.size())` antes de subtrair.
2. **Overflow de `int` em somas de janela:** use `long long` ao acumular somas de subarrays.
3. **Divisão inteira / imprecisão de `double` ao checar médias:** para testar se `media >= limiar`, prefira `soma >= static_cast<long long>(limiar) * k`.
4. **Esquecer de converter `char` para `unsigned char`** ao indexar `std::array<int, 256>`.
5. **Saltar `esquerda` para trás:** ao usar mapa de última posição, faça `if (ultima_pos[c] >= esquerda) esquerda = ultima_pos[c] + 1;`, nunca `esquerda = ultima_pos[c] + 1` sem checar, pois uma ocorrência antiga fora da janela puxaria `esquerda` para trás!
6. **Devolver a sentinela de mínimo:** se nenhuma janela válida foi encontrada, converta `n + 1` em `0` antes de retornar.

---

## 9. Como testar seu código

No Windows (PowerShell), a partir da raiz do workspace:

```powershell
.\scripts\beremiz.ps1 run trilhas/cpp/exercicios/05_janela_deslizante/exercicio_01.cpp
```

No Linux/macOS:

```bash
./scripts/beremiz.sh run trilhas/cpp/exercicios/05_janela_deslizante/exercicio_01.cpp
```

---

## 10. Mapa do módulo

**Competências (6):** janela de tamanho fixo · janela variável com encolhimento · janela sem duplicados · janela de menor comprimento alvo · janela com frequências e substituições · janela de anagrama/cobertura.

**Bosses LeetCode:**
- #121 — Best Time to Buy and Sell Stock (Easy)
- #209 — Minimum Size Subarray Sum (Medium)
- #3 — Longest Substring Without Repeating Characters (Medium)
- #424 — Longest Repeating Character Replacement (Medium)

**Etapa opcional pós-módulo:** Vida Real — médias móveis com `std::span`, rate limiters com `std::deque` e monitoramento de picos em streams de eventos.

---

> *"Quando a moldura desliza sem perder a memória do que já contou, o trabalho de mil passos cabe no tempo de um único olhar."* — Beremiz
