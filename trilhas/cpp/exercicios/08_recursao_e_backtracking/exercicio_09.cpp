/*
Exercício 09 — Combination Sum (LeetCode 39)

Enunciado:
Dado um vetor candidatos de inteiros positivos distintos e um inteiro alvo,
implemente combinacoes_soma(candidatos, alvo) para retornar todas as
combinações únicas de candidatos cuja soma seja exatamente alvo. O mesmo número
pode ser escolhido quantas vezes forem necessárias. Duas combinações são únicas
se a frequência de ao menos um número escolhido for diferente. Ordene uma cópia
dos candidatos para aplicar poda antecipada quando o valor atual ultrapassar o
restante. Se candidatos estiver vazio ou alvo <= 0, retorne {}.

Exemplos:
    combinacoes_soma({2, 3, 6, 7}, 7)   -> {{2, 2, 3}, {7}}
    combinacoes_soma({2, 3, 5}, 8)      -> {{2, 2, 2, 2}, {2, 3, 3}, {3, 5}}
    combinacoes_soma({2}, 1)            -> {}
    combinacoes_soma({5}, 5)            -> {{5}}

Restrições:
    0 <= candidatos.size() <= 30
    1 <= candidatos[i] <= 200 (todos positivos e distintos)
    0 <= alvo <= 40
    Não modifique o vetor recebido.
    Modo fundamentos: implemente manualmente com backtracking e poda. Proibido
    usar std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: exponencial no pior caso O(N^(T/M)), reduzido fortemente pela poda.
    Espaço extra: O(T/M) para profundidade da pilha (M = menor candidato, T = alvo).
*/

#include <algorithm>
#include <cstddef>
#include <vector>

void explorar_soma(std::size_t inicio,
                   int restante,
                   const std::vector<int>& ordenados,
                   std::vector<int>& atual,
                   std::vector<std::vector<int>>& resultados) {
    if (restante == 0) {
        resultados.push_back(atual);
        return;
    }

    for (std::size_t i = inicio; i < ordenados.size(); ++i) {
        if (ordenados[i] > restante) {
            break;
        }
        atual.push_back(ordenados[i]);
        explorar_soma(i, restante - ordenados[i], ordenados, atual, resultados);
        atual.pop_back();
    }
}

std::vector<std::vector<int>> combinacoes_soma(const std::vector<int>& candidatos,
                                               int alvo) {
    if (candidatos.empty() || alvo <= 0) {
        return {};
    }

    std::vector<int> ordenados = candidatos;
    std::sort(ordenados.begin(), ordenados.end());

    std::vector<std::vector<int>> resultados;
    std::vector<int> atual;
    explorar_soma(0, alvo, ordenados, atual, resultados);
    return resultados;
}
