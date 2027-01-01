/*
Prática 02 — Compactação e Deduplicação de Fluxo ETL (Vida Real)

Enunciado:
Em uma etapa de limpeza de um pipeline ETL, recebemos um lote de registros onde
cada registro possui id (long long), valido (bool) e versao (int). Implemente a
função limpar_e_deduplicar_lote(lote), que realiza três operações idiomáticas
in-place sobre o vetor recebido por valor:
1. Remove todos os registros com valido == false usando std::erase_if (C++20).
2. Ordena os registros restantes por id crescente mantendo a ordem relativa de
   registros com o mesmo id (std::stable_sort).
3. Deduplica registros consecutivos com o mesmo id usando std::unique + erase,
   mantendo a primeira ocorrência válida de cada id.
Devolva o vetor compactado resultante.

Exemplos:
    lote = {
        {20, true, 1}, {10, false, 1}, {10, true, 2}, {20, true, 3}, {10, true, 4}
    }
    Resultado:
        {{10, true, 2}, {20, true, 1}}

Restrições:
    0 <= lote.size() <= 100_000
    Quando houver múltiplos registros válidos com o mesmo id, prevalece o que
    apareceu primeiro no lote original.
    Modo vida_real: use std::erase_if, std::stable_sort e std::unique da STL
    C++20.

Complexidade esperada:
    Tempo: O(n log n), dominado por std::stable_sort (filtragem e deduplicação
    são O(n)).
    Espaço extra: O(n) no pior caso do buffer interno de std::stable_sort.
*/

#include <algorithm>
#include <vector>

struct RegistroEtl {
    long long id;
    bool valido;
    int versao;

    bool operator==(const RegistroEtl&) const = default;
};

std::vector<RegistroEtl> limpar_e_deduplicar_lote(std::vector<RegistroEtl> lote) {
    std::erase_if(lote, [](const RegistroEtl& r) { return !r.valido; });

    std::stable_sort(lote.begin(), lote.end(),
                     [](const RegistroEtl& a, const RegistroEtl& b) {
                         return a.id < b.id;
                     });

    auto novo_fim = std::unique(lote.begin(), lote.end(),
                                [](const RegistroEtl& a, const RegistroEtl& b) {
                                    return a.id == b.id;
                                });
    lote.erase(novo_fim, lote.end());

    return lote;
}
