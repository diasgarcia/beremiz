/*
Exercício 02 — Fibonacci Number (LeetCode 509)

Enunciado:
A sequência de Fibonacci é definida por F(0) = 0, F(1) = 1 e, para todo n >= 2,
F(n) = F(n - 1) + F(n - 2). Implemente fibonacci_memo(n, memo) e fibonacci(n)
usando recursão com memoização para calcular F(n) sem recalcular subproblemas
repetidos. Para n <= 0, retorne 0.

Exemplos:
    fibonacci(0)   -> 0
    fibonacci(1)   -> 1
    fibonacci(2)   -> 1
    fibonacci(4)   -> 3
    fibonacci(10)  -> 55

Restrições:
    0 <= n <= 45 (o resultado cabe em int de 32 bits).
    Modo fundamentos: proibido usar std::next_permutation, std::prev_permutation
    e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada estado de 0 até n é calculado no máximo uma vez.
    Espaço extra: O(n) — vetor de memoização e pilha de recursão.
*/

#include <cstddef>
#include <vector>

int fibonacci_memo(int n, std::vector<int>& memo) {
    if (n <= 1) {
        return n;
    }
    if (memo[static_cast<std::size_t>(n)] != -1) {
        return memo[static_cast<std::size_t>(n)];
    }

    memo[static_cast<std::size_t>(n)] =
        fibonacci_memo(n - 1, memo) + fibonacci_memo(n - 2, memo);
    return memo[static_cast<std::size_t>(n)];
}

int fibonacci(int n) {
    if (n <= 0) {
        return 0;
    }
    std::vector<int> memo(static_cast<std::size_t>(n) + 1, -1);
    return fibonacci_memo(n, memo);
}
