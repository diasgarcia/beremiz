/*
Exercício 01 — A Soma dos Degraus Recursivos

Enunciado:
Dado um número inteiro n (positivo, zero ou negativo), implemente a função
recursiva somar_digitos_recursivo(n) que retorna a soma dos dígitos decimais de
|n|. Resolva usando recursão com caso-base explícito (quando o número já tem um
único dígito) e passo de redução dividindo por 10 a cada chamada.

Exemplos:
    somar_digitos_recursivo(0)          -> 0
    somar_digitos_recursivo(7)          -> 7
    somar_digitos_recursivo(1234)       -> 10
    somar_digitos_recursivo(-905)       -> 14
    somar_digitos_recursivo(999999999)  -> 81

Restrições:
    -1_000_000_000_000_000_000 <= n <= 1_000_000_000_000_000_000
    Resolva recursivamente sem converter para string.
    Modo fundamentos: proibido usar std::next_permutation, std::prev_permutation
    e bibliotecas externas.

Complexidade esperada:
    Tempo: O(log10 |n|) — uma chamada por dígito.
    Espaço extra: O(log10 |n|) — profundidade da pilha de chamadas.
*/

int somar_digitos_recursivo(long long n) {
    if (n < 0) {
        return somar_digitos_recursivo(-n);
    }
    if (n < 10) {
        return static_cast<int>(n);
    }
    return static_cast<int>(n % 10) + somar_digitos_recursivo(n / 10);
}
