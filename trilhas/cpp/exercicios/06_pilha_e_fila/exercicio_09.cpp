/*
Exercício 09 — Contador de Requisições Recentes com Fila FIFO

Enunciado:
Dado um vetor de inteiros timestamps representando instantes de chegada de
requisições em ordem estritamente crescente e um inteiro não negativo janela,
implemente a função contar_requisicoes_recentes(timestamps, janela), que
devolve um vetor do mesmo tamanho onde a posição i informa quantas requisições
chegaram no intervalo fechado [timestamps[i] - janela, timestamps[i]]
(incluindo a própria requisição i). Se timestamps estiver vazio, devolva um
vetor vazio. Se janela < 0, devolva zeros do mesmo tamanho.

Exemplos:
    contar_requisicoes_recentes({1, 100, 3001, 3002}, 3000) -> {1, 2, 3, 3}
    contar_requisicoes_recentes({10, 20, 30}, 0)            -> {1, 1, 1}
    contar_requisicoes_recentes({10, 20, 30}, 100)          -> {1, 2, 3}
    contar_requisicoes_recentes({}, 3000)                   -> {}

Restrições:
    0 <= timestamps.size() <= 100_000
    0 <= timestamps[i] <= 1'000'000'000 (estritamente crescente)
    Não modifique o vetor de entrada.
    Modo fundamentos: use fila FIFO real (std::queue ou std::deque) com
    remoção em O(1) na frente, evitando erase(begin()) em std::vector.

Complexidade esperada:
    Tempo: O(n) amortizado, onde n = timestamps.size().
    Espaço extra: O(n).
*/

#include <queue>
#include <vector>

std::vector<int> contar_requisicoes_recentes(const std::vector<int>& timestamps,
                                             int janela) {
    if (janela < 0) {
        return std::vector<int>(timestamps.size(), 0);
    }

    std::queue<long long> fila;
    std::vector<int> contagens;
    contagens.reserve(timestamps.size());

    for (int t : timestamps) {
        const long long atual = static_cast<long long>(t);
        const long long limite_inferior = atual - static_cast<long long>(janela);
        fila.push(atual);
        while (!fila.empty() && fila.front() < limite_inferior) {
            fila.pop();
        }
        contagens.push_back(static_cast<int>(fila.size()));
    }

    return contagens;
}
