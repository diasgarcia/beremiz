/*
Prática 03 — Soma de Árvore de Diretórios Profunda com Pilha Explícita

Enunciado:
Um analisador de disco representa diretórios e arquivos como uma árvore com nós
numerados de 0 a n - 1. O vetor filhos[u] lista os filhos diretos do nó u e
tamanhos[u] informa o tamanho próprio em bytes do nó u. Como diretórios podem
ter dezenas de milhares de níveis de profundidade, uma travessia recursiva pode
estourar a pilha de chamadas. Implemente somar_tamanhos_diretorio(raiz, filhos,
tamanhos) usando uma pilha explícita (std::vector<int>) para somar todos os
bytes da subárvore iniciada em raiz. Se raiz for inválida (fora de
[0, tamanhos.size() - 1]), retorne 0.

Exemplos:
    filhos = {{1, 2}, {3}, {}, {}}, tamanhos = {0, 100, 250, 50}
    somar_tamanhos_diretorio(0, filhos, tamanhos) -> 400
    somar_tamanhos_diretorio(1, filhos, tamanhos) -> 150
    somar_tamanhos_diretorio(2, filhos, tamanhos) -> 250

Restrições:
    0 <= tamanhos.size() <= 200_000
    0 <= tamanhos[i] <= 1_000_000_000_000
    A estrutura é uma árvore sem ciclos.
    Não modifique os vetores recebidos.
    Modo vida_real: use pilha explícita no heap (std::vector<int>) em vez de
    recursão para suportar profundidade arbitrária sem stack overflow.

Complexidade esperada:
    Tempo: O(V + E) — visita cada nó e aresta da subárvore uma única vez.
    Espaço extra: O(V) no pior caso para a pilha explícita no heap.
*/

#include <cstddef>
#include <vector>

long long somar_tamanhos_diretorio(
    int raiz,
    const std::vector<std::vector<int>>& filhos,
    const std::vector<long long>& tamanhos
) {
    if (raiz < 0 || static_cast<std::size_t>(raiz) >= tamanhos.size()) {
        return 0;
    }

    long long total = 0;
    std::vector<int> pilha;
    pilha.push_back(raiz);

    while (!pilha.empty()) {
        const int atual = pilha.back();
        pilha.pop_back();
        total += tamanhos[static_cast<std::size_t>(atual)];

        if (static_cast<std::size_t>(atual) < filhos.size()) {
            for (int filho : filhos[static_cast<std::size_t>(atual)]) {
                pilha.push_back(filho);
            }
        }
    }

    return total;
}
