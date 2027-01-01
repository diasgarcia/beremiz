/*
Exercício 04 — O Manifesto do Armazém do Porto

Enunciado:
No armazém do porto, cada lote de mercadorias recebe um código numérico
inteiro (pode ser positivo, negativo ou zero). Antes de liberar um caminhão,
o conferente consulta o manifesto — a lista com os códigos dos lotes que
estão no armazém — para saber se o código procurado já está registrado.
Implemente a função existe_no_manifesto(codigos, procurado), que devolve
true se o código procurado aparecer pelo menos uma vez na lista e false caso
contrário. A lista pode conter códigos repetidos e pode estar vazia (nesse
caso, a resposta é false). Assim que localizar o código procurado, a função
deve interromper a varredura e devolver true imediatamente (retorno
antecipado); só depois de percorrer a lista inteira sem encontrar é que
devolve false. Trate a lista recebida como somente leitura (não modifique a
entrada).

Exemplos:
    existe_no_manifesto({}, 7)                                      -> false
    existe_no_manifesto({42}, 42)                                   -> true
    existe_no_manifesto({42}, 7)                                    -> false
    existe_no_manifesto({9, 3, 5, 1, 8}, 9)                         -> true
    existe_no_manifesto({9, 3, 5, 1, 8}, 8)                         -> true
    existe_no_manifesto({9, 3, 5, 1, 8}, 4)                         -> false
    existe_no_manifesto({-5, -2, -8, -1}, -8)                       -> true
    existe_no_manifesto({0, 0, 0}, 0)                               -> true
    existe_no_manifesto({6, 2, 6, 2, 6}, 6)                         -> true
    existe_no_manifesto({-3000000000, 1000000000000}, 1000000000000) -> true

Restrições:
    0 <= codigos.size() <= 100_000
    -1'000'000'000'000 <= codigos[i] <= 1'000'000'000'000
    -1'000'000'000'000 <= procurado <= 1'000'000'000'000
    Os códigos podem ultrapassar os limites de int de 32 bits; por isso o
    vetor recebido e o alvo são long long.
    A lista pode conter códigos repetidos.
    Lista vazia devolve false.
    Não modifique o vetor recebido.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) no pior caso (alvo ausente ou na última posição) e O(1) no
    melhor caso (alvo na primeira posição), graças ao retorno antecipado.
    Espaço extra: O(1) — nenhuma estrutura auxiliar.
*/

#include <vector>

bool existe_no_manifesto(const std::vector<long long>& codigos, long long procurado) {
    for (long long codigo : codigos) {
        if (codigo == procurado) {
            return true;
        }
    }

    return false;
}
