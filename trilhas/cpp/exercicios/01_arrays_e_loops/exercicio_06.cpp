/*
Exercício 06 — O Espelho do Salão de Córdoba

Enunciado:
O salão de espelhos do palácio de Córdoba exibe uma parede de azulejos cujos
códigos inteiros foram anotados pelo mestre de cerimônias numa lista, na
ordem em que estão dispostos da esquerda para a direita (os códigos podem ser
positivos, negativos ou zero, e um mesmo código pode aparecer várias vezes).
Para montar a parede gêmea refletida no lado oposto do corredor, ele precisa
de uma NOVA lista com os mesmos códigos, porém na ordem inversa: o último
azulejo da lista original deve ser o primeiro da nova lista, o penúltimo deve
ser o segundo, e assim por diante. Implemente a função
espelhar_ordem(azulejos), que devolve um std::vector<int> com os códigos de
azulejos em ordem inversa. A lista recebida deve ser tratada como somente
leitura: não modifique a entrada nem devolva a própria entrada — construa e
devolva uma nova coleção. Se a lista estiver vazia, devolva uma lista vazia.

Exemplos:
    espelhar_ordem({})                                    -> {}
    espelhar_ordem({42})                                  -> {42}
    espelhar_ordem({1, 2})                                -> {2, 1}
    espelhar_ordem({1, 2, 3, 4, 5})                       -> {5, 4, 3, 2, 1}
    espelhar_ordem({9, 3, 5, 1, 8})                       -> {8, 1, 5, 3, 9}
    espelhar_ordem({7, 7, 7, 7})                          -> {7, 7, 7, 7}
    espelhar_ordem({1, 0, 1})                             -> {1, 0, 1}
    espelhar_ordem({-5, -2, -8, -1})                      -> {-1, -8, -2, -5}
    espelhar_ordem({0, 0, 0})                             -> {0, 0, 0}
    espelhar_ordem({-3, 0, 5, 0, -1})                     -> {-1, 0, 5, 0, -3}
    espelhar_ordem({2000000000, -2000000000, 1500000000}) -> {1500000000, -2000000000, 2000000000}

Restrições:
    0 <= azulejos.size() <= 100_000
    -2'147'483'648 <= azulejos[i] <= 2'147'483'647 (qualquer int de 32 bits)
    O vetor devolvido tem o mesmo tamanho da entrada.
    Lista vazia devolve lista vazia.
    A lista não está ordenada e pode conter códigos repetidos.
    Não modifique o vetor recebido: construa e devolva um novo vetor.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::reverse, std::accumulate, std::transform, std::copy_if,
    std::count_if, std::max_element, std::min_element, std::sort,
    std::stable_sort, std::unordered_map, std::unordered_set, std::map,
    std::set, <regex>, std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista, onde n = azulejos.size().
    Espaço extra: O(n) — o novo vetor devolvido tem o mesmo tamanho da
    entrada; além dele, apenas variáveis de controle do laço.
*/

#include <vector>

std::vector<int> espelhar_ordem(const std::vector<int>& azulejos) {
    const std::size_t n = azulejos.size();
    std::vector<int> espelhado(n);

    for (std::size_t i = 0; i < n; ++i) {
        espelhado[i] = azulejos[n - 1 - i];
    }

    return espelhado;
}
