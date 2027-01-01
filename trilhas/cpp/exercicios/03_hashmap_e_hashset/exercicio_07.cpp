/*
Exercício 07 — Pares de Pesos na Balança

Enunciado:
Um ourives tem uma coleção de pesos inteiros (positivos, negativos ou zero) e
precisa saber se existem dois pesos em posições distintas cuja soma seja
exatamente igual a um alvo dado. Um mesmo peso não pode ser usado duas vezes
para atingir o alvo (por exemplo, {3} com alvo 6 devolve false, enquanto
{3, 3} com alvo 6 devolve true). Implemente a função existe_par_com_soma(valores,
alvo), que devolve true se existir tal par de índices distintos e false caso
contrário. Não modifique o vetor recebido.

Exemplos:
    existe_par_com_soma({2, 7, 11, 15}, 9)        -> true
    existe_par_com_soma({3, 2, 4}, 6)             -> true
    existe_par_com_soma({3, 1, 5}, 6)             -> true
    existe_par_com_soma({3, 1, 4}, 6)             -> false
    existe_par_com_soma({3, 3}, 6)                -> true
    existe_par_com_soma({3}, 6)                   -> false
    existe_par_com_soma({}, 0)                    -> false
    existe_par_com_soma({-4, -1, 0, 5}, -5)       -> true

Restrições:
    0 <= valores.size() <= 100_000
    -1'000'000'000'000 <= valores[i], alvo <= 1'000'000'000'000
    Os dois elementos do par precisam estar em índices distintos.
    Não modifique o vetor recebido.
    Modo fundamentos: faça uma única passagem usando std::unordered_set e
    verifique o complemento antes de inserir o elemento atual. Não use
    std::sort nem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio, onde n = valores.size().
    Espaço extra: O(n) para armazenar os valores já vistos.
*/

#include <unordered_set>
#include <vector>

bool existe_par_com_soma(const std::vector<long long>& valores, long long alvo) {
    std::unordered_set<long long> vistos;
    vistos.reserve(valores.size());

    for (long long valor : valores) {
        const long long complemento = alvo - valor;
        if (vistos.contains(complemento)) {
            return true;
        }
        vistos.insert(valor);
    }

    return false;
}
