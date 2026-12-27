# Guia de Revisão Idiomática — C++ (C++20)

Aplique estas regras em conjunto com `.beremiz/agentes/revisor.md`.

## Padrão Idiomático (C++20 Moderno)

- **Passagem de parâmetros:** usar `const std::vector<T>&`, `const std::string&` ou `std::string_view` para evitar cópias desnecessárias quando a entrada não é modificada.
- **Sem gerenciamento manual perigoso:** evitar `new`/`delete` manuais; preferir contêineres STL (`std::vector`, `std::string`) e `std::unique_ptr` quando necessário.
- **Atenção a tipos e overflow:**
  - Cuidado com `size_t` sem sinal em loops reversos (`size_t i = v.size() - 1` causa underflow quando `v` está vazio!).
  - Usar `long long` quando somas/produtos puderem estourar `int` de 32 bits.
- **Compilação limpa:** zero warnings com `-Wall -Wextra`.
- **Sem `using namespace std;` em headers** (em arquivos de exercício isolados é preferível qualificar `std::` para clareza).

## Modo `fundamentos` vs Modo `vida_real`

- **Em `fundamentos` (Módulos 1–2):** laços manuais (`for`, range-for, `while`), sem `std::accumulate`, `std::sort`, `std::unordered_map`/`std::unordered_set` antes do Módulo 3, sem `<regex>`.
- **Em `vida_real` (etapa opcional pós-módulo):** incentivar `<algorithm>`, `<numeric>`, `<ranges>`, `std::lower_bound`, `std::unordered_map`, `std::string_view` e explicar a complexidade garantida pelo padrão C++.
