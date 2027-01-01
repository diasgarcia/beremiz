/*
Exercício 01 — O Catálogo do Bibliotecário

Enunciado:
O bibliotecário mantém uma lista crescente de códigos numéricos distintos dos
manuscritos arquivados. Implemente a função buscar_codigo(codigos, alvo), que
usa busca binária em intervalo fechado [esq, dir] para retornar o índice exato
onde alvo aparece no vetor, ou -1 caso o código não exista no catálogo. Use o
cálculo seguro do meio esq + (dir - esq) / 2 e não modifique o vetor recebido.

Exemplos:
    buscar_codigo({}, 10)                       -> -1
    buscar_codigo({7}, 7)                       -> 0
    buscar_codigo({7}, 5)                       -> -1
    buscar_codigo({-10, -3, 0, 5, 12}, 5)       -> 3
    buscar_codigo({-10, -3, 0, 5, 12}, 4)       -> -1

Restrições:
    0 <= codigos.size() <= 200_000
    -2_000_000_000 <= codigos[i], alvo <= 2_000_000_000
    O vetor está ordenado de forma estritamente crescente.
    Não modifique o vetor recebido.
    Modo fundamentos: implemente a busca binária manualmente. Proibido usar
    std::binary_search, std::lower_bound, std::upper_bound e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(log n) — cada iteração descarta metade do intervalo.
    Espaço extra: O(1) — apenas índices auxiliares.
*/

#include <vector>

int buscar_codigo(const std::vector<int>& codigos, int alvo) {
    int esq = 0;
    int dir = static_cast<int>(codigos.size()) - 1;

    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        if (codigos[meio] == alvo) {
            return meio;
        }
        if (codigos[meio] < alvo) {
            esq = meio + 1;
        } else {
            dir = meio - 1;
        }
    }

    return -1;
}
