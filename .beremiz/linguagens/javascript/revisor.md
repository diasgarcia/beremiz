# Guia de Revisão Idiomática — JavaScript (ESM Moderno)

Aplique estas regras em conjunto com `.beremiz/agentes/revisor.md`.

## Padrão Idiomático (JavaScript Moderno)

- **Escopo seguro:** usar `const` por padrão e `let` somente quando houver reatribuição — nunca usar `var`.
- **Igualdade estrita:** sempre `===` e `!==`, nunca `==` ou `!=`.
- **Imutabilidade de entrada:** não mutar o array/objeto recebido salvo se o enunciado pedir operação *in-place*.
- **Armadilhas clássicas de JS:**
  - `Array.prototype.sort()` ordena lexicograficamente se não receber comparador `(a, b) => a - b`!
  - Acesso fora dos limites retorna `undefined` silenciosamente (cuidado com `i <= arr.length`).
- **JSDoc em texto simples:** documentar claramente parâmetros, retorno, exemplos e complexidade esperada.

## Modo `fundamentos` vs Modo `vida_real`

- **Em `fundamentos` (Módulos 1–2):** laços manuais (`for`, `for...of`, `while`), sem `map`, `filter`, `reduce`, `forEach`, `sort`, regex e sem `Map`/`Set` antes do Módulo 3.
- **Em `vida_real` (etapa opcional pós-módulo):** incentivar `map`, `filter`, `reduce`, `Map`, `Set`, `Object.groupBy`, `toSorted`, `String.prototype` e regex quando deixarem a solução mais clara, explicando a complexidade real.
