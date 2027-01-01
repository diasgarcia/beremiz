/*
Exercício 01 — O Registro dos Selos Reais

Enunciado:
Nos portões de Bagdá, os guardas possuem uma lista de códigos inteiros de selos
reais autorizados a entrar sem taxa na caravana. Ao longo do dia, diversas
caravanas apresentam seus selos numa segunda lista, podendo repetir o mesmo
código várias vezes. Implemente a função contar_selos_autorizados(autorizados,
apresentados), que devolve quantos selos da lista apresentados pertencem ao
conjunto de códigos autorizados. Cada ocorrência válida em apresentados deve
ser contada individualmente, mesmo que o mesmo selo apareça mais de uma vez em
autorizados ou em apresentados. Não modifique nenhum dos vetores recebidos.

Exemplos:
    contar_selos_autorizados({10, 20, 30}, {20, 99, 10, 20})   -> 3
    contar_selos_autorizados({}, {1, 2, 3})                    -> 0
    contar_selos_autorizados({5, 5, 5}, {5, 5})                -> 2
    contar_selos_autorizados({-5, 0, 7}, {-5, 0, 12})          -> 2
    contar_selos_autorizados({1, 2}, {3, 4, 5})                -> 0

Restrições:
    0 <= autorizados.size() <= 100_000
    0 <= apresentados.size() <= 100_000
    Os códigos podem ser positivos, negativos ou zero, e ambas as listas podem
    conter elementos repetidos.
    Não modifique os vetores recebidos.
    Modo fundamentos: use std::unordered_set para consulta de pertinência em
    O(1) médio. Não use std::sort nem bibliotecas externas.

Complexidade esperada:
    Tempo: O(a + p) médio, onde a = autorizados.size() e p = apresentados.size().
    Espaço extra: O(a) para armazenar o conjunto de selos autorizados.
*/

#include <unordered_set>
#include <vector>

int contar_selos_autorizados(const std::vector<int>& autorizados,
                             const std::vector<int>& apresentados) {
    if (autorizados.empty() || apresentados.empty()) {
        return 0;
    }

    std::unordered_set<int> permitidos;
    permitidos.reserve(autorizados.size());
    for (int selo : autorizados) {
        permitidos.insert(selo);
    }

    int total = 0;
    for (int selo : apresentados) {
        if (permitidos.contains(selo)) {
            ++total;
        }
    }

    return total;
}
