# Guia de Revisão Idiomática — TypeScript

Aplique estas regras em conjunto com `.beremiz/agentes/revisor.md`.

## Padrão Idiomático (100% TypeScript)

- **Tipos explícitos na assinatura:** todos os parâmetros e o tipo de retorno devem ser tipados explicitamente.
- **`readonly` para entradas:** use `readonly number[]`, `readonly string[]` sempre que a função não deva mutar o array de entrada.
- **Sem `any` nem casts desnecessários (`as`):** preservar segurança de tipos real; usar `===`/`!==`, `const` por padrão e `let` apenas quando houver reatribuição.
- **Sintaxe TypeScript erasable (Node 22+/24+):** preferir `import type` para tipos, evitar `enum` e *parameter properties* em construtores.
- **JSDoc em texto simples:** sem HTML nem Markdown nos comentários do enunciado.

## Modo `fundamentos` vs Modo `vida_real`

- **Em `fundamentos` (Módulos 1–2):** laços manuais (`for`, `for...of`, `while`), sem `map`, `filter`, `reduce`, `forEach`, `sort`, regex e sem `Map`/`Set` antes do Módulo 3.
- **Em `vida_real` (etapa opcional pós-módulo):** incentivar `map`, `filter`, `reduce`, `Map`, `Set`, `Object.groupBy`, `toSorted`, regex e pipelines legíveis, explicando o custo Big-O e alocações intermediárias.
