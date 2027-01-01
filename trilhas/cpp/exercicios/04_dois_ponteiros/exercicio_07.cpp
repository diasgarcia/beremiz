/*
Exercício 07 — Boss LeetCode 167: Two Sum II - Input Array Is Sorted

Enunciado:
Dado um vetor de inteiros numeros já ordenado em ordem não decrescente e um
inteiro alvo, encontre dois elementos em posições distintas cuja soma seja
exatamente igual a alvo. Implemente a função
dois_elementos_ordenado(numeros, alvo), devolvendo seus índices baseados em 1
(1-based): {indice1, indice2}, com 1 <= indice1 < indice2 <= numeros.size().
Se não existir nenhum par que some alvo (ou o vetor tiver menos de 2
elementos), devolva {}. Resolva em tempo O(n) e espaço extra O(1) usando dois
ponteiros convergentes nas extremidades, sem usar HashMap. Não modifique o
vetor recebido.

Exemplos:
    dois_elementos_ordenado({2, 7, 11, 15}, 9)    -> {1, 2}
    dois_elementos_ordenado({2, 3, 4}, 6)         -> {1, 3}
    dois_elementos_ordenado({-1, 0}, -1)          -> {1, 2}
    dois_elementos_ordenado({1, 2, 3, 4}, 10)     -> {}
    dois_elementos_ordenado({}, 0)                -> {}
    dois_elementos_ordenado({3, 3}, 6)            -> {1, 2}

Restrições:
    0 <= numeros.size() <= 100_000
    -1'000'000'000 <= numeros[i], alvo <= 1'000'000'000
    Os índices retornados seguem a convenção 1-based do LeetCode 167.
    Calcule a soma em long long para evitar overflow em valores extremos.
    Use dois ponteiros convergentes (esq e dir) com O(1) de espaço extra.
    Não modifique o vetor recebido. Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = numeros.size().
    Espaço extra: O(1).
*/

#include <vector>

std::vector<int> dois_elementos_ordenado(const std::vector<int>& numeros, int alvo) {
    int esq = 0;
    int dir = static_cast<int>(numeros.size()) - 1;
    const long long alvo_ll = static_cast<long long>(alvo);

    while (esq < dir) {
        const long long soma =
            static_cast<long long>(numeros[static_cast<std::size_t>(esq)]) +
            static_cast<long long>(numeros[static_cast<std::size_t>(dir)]);

        if (soma == alvo_ll) {
            return {esq + 1, dir + 1};
        }
        if (soma < alvo_ll) {
            ++esq;
        } else {
            --dir;
        }
    }

    return {};
}
