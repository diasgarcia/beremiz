/*
Exercício 03 — O Primeiro Degrau Permitido

Enunciado:
Dado um vetor ordenado valores (que pode conter elementos repetidos) e um
inteiro alvo, implemente encontrar_primeiro_maior_ou_igual(valores, alvo) para
retornar o menor índice i tal que valores[i] >= alvo. Se todos os elementos
forem estritamente menores que alvo (ou se o vetor estiver vazio), retorne o
tamanho do vetor. Use busca binária manual com intervalo semiaberto [esq, dir).

Exemplos:
    encontrar_primeiro_maior_ou_igual({}, 5)                -> 0
    encontrar_primeiro_maior_ou_igual({2, 4, 4, 4, 9}, 4)   -> 1
    encontrar_primeiro_maior_ou_igual({2, 4, 4, 4, 9}, 5)   -> 4
    encontrar_primeiro_maior_ou_igual({2, 4, 4, 4, 9}, 10)  -> 5
    encontrar_primeiro_maior_ou_igual({5, 5, 5, 5}, 5)      -> 0

Restrições:
    0 <= valores.size() <= 200_000
    -1_000_000_000 <= valores[i], alvo <= 1_000_000_000
    O vetor está em ordem não decrescente (pode haver duplicados).
    Não modifique o vetor recebido.
    Modo fundamentos: implemente a busca binária manualmente. Proibido usar
    std::binary_search, std::lower_bound, std::upper_bound e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(log n).
    Espaço extra: O(1).
*/

#include <vector>

int encontrar_primeiro_maior_ou_igual(const std::vector<int>& valores, int alvo) {
    int esq = 0;
    int dir = static_cast<int>(valores.size());

    while (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        if (valores[meio] < alvo) {
            esq = meio + 1;
        } else {
            dir = meio;
        }
    }

    return esq;
}
