/*
Exercício 10 — Koko Eating Bananas (LeetCode 875)

Enunciado:
Koko tem n pilhas de bananas, onde a pilha i possui pilhas[i] bananas. Os
guardas retornam em h horas. A cada hora, Koko escolhe uma pilha e come k
bananas dela; se a pilha tiver menos que k bananas, ela come toda a pilha e
não come mais naquela hora. Implemente horas_necessarias(pilhas, velocidade) e
velocidade_minima_koko(pilhas, h) para retornar o menor inteiro positivo k que
permite comer todas as bananas em no máximo h horas. Para vetor vazio, retorne
0.

Exemplos:
    velocidade_minima_koko({3, 6, 7, 11}, 8)         -> 4
    velocidade_minima_koko({30, 11, 23, 4, 20}, 5)   -> 30
    velocidade_minima_koko({30, 11, 23, 4, 20}, 6)   -> 23
    velocidade_minima_koko({}, 5)                    -> 0

Restrições:
    0 <= pilhas.size() <= 100_000
    pilhas.size() <= h <= 1_000_000_000 (quando não vazio)
    1 <= pilhas[i] <= 1_000_000_000
    Use long long para evitar overflow ao somar horas.
    Não modifique o vetor recebido.
    Modo fundamentos: implemente a busca binária manualmente. Proibido usar
    std::binary_search, std::lower_bound, std::upper_bound e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n log M), onde M é o tamanho da maior pilha.
    Espaço extra: O(1).
*/

#include <vector>

long long horas_necessarias(const std::vector<int>& pilhas, int velocidade) {
    long long total = 0;
    const long long vel = velocidade;
    for (int pilha : pilhas) {
        total += (static_cast<long long>(pilha) + vel - 1) / vel;
    }
    return total;
}

int velocidade_minima_koko(const std::vector<int>& pilhas, int h) {
    if (pilhas.empty()) {
        return 0;
    }

    int maior_pilha = 1;
    for (int pilha : pilhas) {
        if (pilha > maior_pilha) {
            maior_pilha = pilha;
        }
    }

    int esq = 1;
    int dir = maior_pilha;

    while (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        if (horas_necessarias(pilhas, meio) <= h) {
            dir = meio;
        } else {
            esq = meio + 1;
        }
    }

    return esq;
}
