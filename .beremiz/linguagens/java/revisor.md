# Guia de Revisão Idiomática — Java (JDK 17+)

Aplique estas regras em conjunto com `.beremiz/agentes/revisor.md`.

## Padrão Idiomático (Java)

- **Tipos primitivos vs Wrappers:** preferir `int`, `long`, `boolean`, `char` em vez de `Integer`/`Boolean` desnecessários (evitar autoboxing em loops).
- **Strings:** usar `StringBuilder` ao construir strings dentro de laços (evitar concatenação `+` repetida em `O(n²)`).
- **Comparação de objetos:** comparar `String` e objetos com `.equals()`, nunca com `==`.
- **Imutabilidade de entrada:** não alterar o array recebido (`int[]`) salvo se o enunciado pedir alteração *in-place*.
- **Cuidado com `null` e limites:** validar array `null`/vazio quando aplicável e verificar `i < array.length` sem *off-by-one*.
- **Organização:** classes em `src/main/java/exercicios/<modulo>/ExercicioNN.java` (ou `vida_real/<modulo>/PraticaNN.java`), nomes de métodos e variáveis em `camelCase` em português.

## Modo `fundamentos` vs Modo `vida_real`

- **Em `fundamentos` (Módulos 1–2):** laços manuais (`for`, enhanced-for, `while`), sem `Stream`, `Collectors`, `Arrays.sort`, regex (`Pattern`/`replaceAll`) e sem `HashMap`/`HashSet` antes do Módulo 3.
- **Em `vida_real` (etapa opcional pós-módulo):** incentivar `Stream API`, `Collectors.groupingBy`, `Map.getOrDefault`/`merge`, `Collections`, `Arrays.binarySearch`, `String.join` e explicar o custo Big-O e overhead real de cada um.
