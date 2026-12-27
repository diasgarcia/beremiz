# Regra de Complexidade Ciclomática (CCN)

Todo exercício criado no Beremiz define um `limite_ccn` explícito.

---

## 1. Como o motor mede CCN

O `beremiz-engine` mede CCN automaticamente em duas camadas:
- **`ast` (`tree-sitter`):** análise sintática exata (ignora strings e comentários) para Python, C++, Java, TypeScript, JavaScript, Go, Rust, C, C# e Ruby.
- **`heuristico` (fallback universal):** lexer genérico configurável para qualquer outra linguagem (ex.: AWK, Lua, Zig, Elixir, Haskell), sempre sinalizado explicitamente na saída.

### Regras de contagem

| Estrutura | Acréscimo ao CCN |
|---|---|
| Entrada da função/método | 1 |
| `if` / `else if` / `elif` | +1 cada |
| `for` / `for-each` / `for...of` / `while` / `do...while` | +1 cada |
| `&&` / `\|\|` / `and` / `or` / `??` | +1 cada |
| `case` / ramo de `switch`/`match` (exceto `default`) | +1 cada |
| Operador ternário (`?:` / `x if cond else y`) | +1 cada |
| `catch` / `except` | +1 cada |

---

## 2. Como escolher `limite_ccn` ao criar um exercício

**Nunca use o valor padrão 10 sem calcular.**
Calcule o CCN da solução ideal limpa e adicione **+1 ou +2 de margem**.

| Solução esperada | CCN base | Limite sugerido |
|---|---|---|
| Retorno simples sem ramificação | 1 | 2 |
| Um loop | 2 | 3 |
| Loop + um `if` | 3 | 4–5 |
| Dois loops aninhados | 3 | 4–5 |
| Loop + dois `if` | 4 | 5–6 |
| Loop + validação inicial + condição composta | 5 | 6–7 |
| Algoritmo com vários ramos (ex.: busca binária / parser manual) | 6–7 | 8–9 |

---

## 3. Interpretação dos status na tabela

| Status | Significado | Bloqueia aprovação? |
|---|---|---|
| `OK` | CCN <= limite (`baixa` <= 40%, `moderada` <= 70%, `alta` > 70%) | Não |
| `ALERTA` | CCN acima do limite definido | **Não** — apenas aviso educativo |
| `SKIP` | Análise ignorada porque os testes falharam | (testes já reprovaram) |
| `INDISP` | Arquivo fonte não encontrado ou inacessível | Não (verificar caminho) |
| `ERRO` | Função/método não encontrado no arquivo | Não (verificar nome em `metodos`) |

`CCN ALERTA` nunca reprova automaticamente, mas o `revisor` deve apontar a oportunidade de simplificação (early return, extrair condição, remover ramo redundante).
