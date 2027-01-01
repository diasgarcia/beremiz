/*
Prática 02 — Git Bisect Automatizado de Regressão

Enunciado:
Em uma linha do tempo de commits, um conjunto de testes passou em todos os
commits iniciais (true) até que uma regressão fez todos os commits seguintes
falharem (false). Implemente encontrar_primeiro_commit_quebrado(status_builds)
para localizar o índice do primeiro commit cujo valor seja false, retornando -1
se o histórico estiver vazio ou se nenhum commit quebrou os testes.

Exemplos:
    encontrar_primeiro_commit_quebrado({true, true, false, false})  -> 2
    encontrar_primeiro_commit_quebrado({false, false, false})       -> 0
    encontrar_primeiro_commit_quebrado({true, true, true})          -> -1
    encontrar_primeiro_commit_quebrado({})                          -> -1

Restrições:
    0 <= status_builds.size() <= 500_000
    O vetor respeita partição monotônica: todos os true vêm antes dos false.
    Não modifique o vetor recebido.
    Modo vida_real: use std::partition_point da biblioteca padrão <algorithm>.

Complexidade esperada:
    Tempo: O(log n).
    Espaço extra: O(1).
*/

#include <algorithm>
#include <iterator>
#include <vector>

int encontrar_primeiro_commit_quebrado(const std::vector<bool>& status_builds) {
    auto it = std::partition_point(
        status_builds.begin(),
        status_builds.end(),
        [](bool passou) { return passou; }
    );

    if (it == status_builds.end()) {
        return -1;
    }

    return static_cast<int>(std::distance(status_builds.begin(), it));
}
