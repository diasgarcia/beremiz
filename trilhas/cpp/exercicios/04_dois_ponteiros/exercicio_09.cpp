/*
Exercício 09 — Boss LeetCode 11: Container With Most Water

Enunciado:
Dado um vetor de inteiros não negativos alturas, onde cada posição i representa
uma parede vertical de altura alturas[i] situada na coordenada x = i, escolha
duas paredes distintas i < j que, junto com o eixo horizontal, formem o
reservatório capaz de armazenar a maior quantidade possível de água. A área do
reservatório formado pelas paredes i e j é (j - i) * min(alturas[i], alturas[j]).
Implemente a função maior_area_reservatorio(alturas), devolvendo a maior área
possível em long long. Se houver menos de duas paredes, devolva 0. Não
modifique o vetor recebido.

Exemplos:
    maior_area_reservatorio({1, 8, 6, 2, 5, 4, 8, 3, 7}) -> 49
    maior_area_reservatorio({1, 1})                      -> 1
    maior_area_reservatorio({0, 5, 0})                   -> 0
    maior_area_reservatorio({})                          -> 0
    maior_area_reservatorio({4, 3, 2, 1, 4})             -> 16

Restrições:
    0 <= alturas.size() <= 100_000
    0 <= alturas[i] <= 1'000'000'000
    Use long long para o cálculo da área (largura * altura pode exceder int).
    Use dois ponteiros convergentes nas extremidades, avançando sempre o
    ponteiro da menor altura (escolha gulosa).
    Não modifique o vetor recebido. Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = alturas.size().
    Espaço extra: O(1).
*/

#include <algorithm>
#include <vector>

long long maior_area_reservatorio(const std::vector<int>& alturas) {
    int esq = 0;
    int dir = static_cast<int>(alturas.size()) - 1;
    long long melhor = 0;

    while (esq < dir) {
        const long long alt_esq = static_cast<long long>(alturas[static_cast<std::size_t>(esq)]);
        const long long alt_dir = static_cast<long long>(alturas[static_cast<std::size_t>(dir)]);
        const long long largura = static_cast<long long>(dir - esq);
        const long long area = largura * std::min(alt_esq, alt_dir);
        if (area > melhor) {
            melhor = area;
        }

        if (alt_esq <= alt_dir) {
            ++esq;
        } else {
            --dir;
        }
    }

    return melhor;
}
