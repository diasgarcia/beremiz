/*
Exercício 03 — Potência por Divisão e Conquista

Enunciado:
Implemente potencia_rapida(base, expoente) para calcular base elevado a
expoente (expoente >= 0) usando divisão e conquista recursiva:
- para expoente == 0, o resultado é 1;
- calcule metade = potencia_rapida(base, expoente / 2) uma única vez;
- se expoente for par, retorne metade * metade;
- se expoente for ímpar, retorne metade * metade * base.

Exemplos:
    potencia_rapida(2, 0)   -> 1
    potencia_rapida(2, 10)  -> 1024
    potencia_rapida(3, 5)   -> 243
    potencia_rapida(-2, 3)  -> -8
    potencia_rapida(-2, 4)  -> 16

Restrições:
    0 <= expoente <= 1_000_000_000
    A resposta para os casos válidos cabe em long long.
    Modo fundamentos: não use std::pow; proibido usar std::next_permutation,
    std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(log expoente).
    Espaço extra: O(log expoente) pela pilha de recursão.
*/

long long potencia_rapida(long long base, int expoente) {
    if (expoente == 0) {
        return 1;
    }

    const long long metade = potencia_rapida(base, expoente / 2);
    if (expoente % 2 == 0) {
        return metade * metade;
    }
    return metade * metade * base;
}
