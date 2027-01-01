/*
Exercício 08 — O Mosaico de Babilônia

Enunciado:
O mestre mosaiquista de Babilônia está montando um grande painel com uma
fileira de azulejos. Cada azulejo recebeu um código inteiro de cor (os códigos
podem ser positivos, negativos ou zero, e um mesmo código pode aparecer em
vários trechos da fileira). Os códigos foram anotados numa lista na ordem em
que os azulejos estão encaixados, da esquerda para a direita. Uma "faixa" é um
trecho formado por azulejos consecutivos que possuem todos o mesmo código de
cor: a faixa começa no primeiro azulejo do trecho, termina quando surge um
azulejo de código diferente ou quando a fileira acaba, e duas faixas vizinhas
têm sempre códigos diferentes. O mestre quer descobrir qual é o comprimento da
maior faixa presente na fileira. Implemente a função
maior_sequencia_igual(cores), que devolve a quantidade de azulejos da maior
faixa, isto é, o maior número de códigos iguais em posições consecutivas.
Se a fileira estiver vazia, devolva 0; um único azulejo forma uma faixa de
comprimento 1. Trate a lista recebida como somente leitura (não modifique a
entrada).

Exemplos:
    maior_sequencia_igual({})                                      -> 0
    maior_sequencia_igual({42})                                    -> 1
    maior_sequencia_igual({7, 7})                                  -> 2
    maior_sequencia_igual({1, 2, 3})                               -> 1
    maior_sequencia_igual({5, 5, 5, 2, 2, 9})                      -> 3
    maior_sequencia_igual({8, 8, 8, 1, 2, 2})                      -> 3
    maior_sequencia_igual({1, 3, 3, 3, 1})                         -> 3
    maior_sequencia_igual({1, 2, 2, 4, 4, 4, 4})                   -> 4
    maior_sequencia_igual({4, 4, 4, 4})                            -> 4
    maior_sequencia_igual({1, 2, 1, 2, 1, 2})                      -> 1
    maior_sequencia_igual({-5, -5, -2, -8, -8, -8, -1})            -> 3
    maior_sequencia_igual({0, 0, 0, 0})                            -> 4
    maior_sequencia_igual({0, 1, 0, 0, -1, 0})                     -> 2
    maior_sequencia_igual({2000000000000, 2000000000000, -2000000000000, 2000000000000}) -> 2

Restrições:
    0 <= cores.size() <= 100_000
    -1'000'000'000'000 <= cores[i] <= 1'000'000'000'000
    Os códigos podem ultrapassar os limites de int de 32 bits; por isso o
    vetor recebido é de long long.
    A faixa é formada por posições consecutivas da lista (sem pular posições);
    dois trechos com o mesmo código separados por um código diferente são
    faixas distintas.
    Lista vazia devolve 0; lista com um elemento devolve 1.
    A lista não está ordenada e pode conter códigos repetidos.
    Não modifique o vetor recebido.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela fileira, onde n = cores.size().
    Espaço extra: O(1) — apenas variáveis de controle dos trechos.
*/

#include <vector>

int maior_sequencia_igual(const std::vector<long long>& cores) {
    if (cores.empty()) {
        return 0;
    }

    int maior = 1;
    int atual = 1;

    for (std::size_t i = 1; i < cores.size(); ++i) {
        if (cores[i] == cores[i - 1]) {
            ++atual;
            if (atual > maior) {
                maior = atual;
            }
        } else {
            atual = 1;
        }
    }

    return maior;
}
