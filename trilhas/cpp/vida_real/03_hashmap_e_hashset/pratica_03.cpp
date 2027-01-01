/*
Prática 03 — Índice Invertido de Busca por Tags (Vida Real)

Enunciado:
Um motor de busca interna indexa um catálogo de documentos, onde cada documento
possui um id inteiro e uma lista de tags (strings). Dada uma lista de tags de
consulta (tags_consulta), implemente a função
buscar_documentos_por_tags(catalogo, tags_consulta), que constrói um índice
invertido (tag -> conjunto ordenado de IDs) usando lookup transparente C++20 e
devolve em ordem crescente todos os IDs de documentos que possuem TODAS as tags
solicitadas (interseção AND). Se tags_consulta estiver vazia ou alguma tag não
existir no catálogo, devolva {}. Não modifique os vetores recebidos.

Exemplos:
    catalogo = {
        {10, {"cpp", "hash", "backend"}},
        {20, {"cpp", "stl"}},
        {30, {"cpp", "hash", "stl"}}
    }
    buscar_documentos_por_tags(catalogo, {"cpp", "hash"}) -> {10, 30}
    buscar_documentos_por_tags(catalogo, {"cpp", "go"})   -> {}
    buscar_documentos_por_tags(catalogo, {})              -> {}

Restrições:
    0 <= catalogo.size() <= 50_000
    Um mesmo documento pode listar a mesma tag mais de uma vez (trate como
    conjunto).
    Os IDs na saída devem estar em ordem crescente e sem repetições.
    Modo vida_real: use hash transparente C++20 (is_transparent),
    std::unordered_map, std::set e std::set_intersection.

Complexidade esperada:
    Construção do índice: O(T log D), onde T é o total de pares (doc, tag).
    Consulta: O(q * D) no pior caso via interseções sucessivas de conjuntos
    ordenados.
*/

#include <algorithm>
#include <functional>
#include <iterator>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

struct Documento {
    int id;
    std::vector<std::string> tags;
};

struct HashStringTransparente {
    using is_transparent = void;

    std::size_t operator()(std::string_view sv) const noexcept {
        return std::hash<std::string_view>{}(sv);
    }
    std::size_t operator()(const std::string& s) const noexcept {
        return std::hash<std::string_view>{}(s);
    }
    std::size_t operator()(const char* s) const noexcept {
        return std::hash<std::string_view>{}(s);
    }
};

using IndiceInvertido =
    std::unordered_map<std::string, std::set<int>, HashStringTransparente, std::equal_to<>>;

IndiceInvertido construir_indice(const std::vector<Documento>& catalogo) {
    IndiceInvertido indice;
    for (const Documento& doc : catalogo) {
        for (const std::string& tag : doc.tags) {
            auto [it, inserido] = indice.try_emplace(tag);
            (void)inserido;
            it->second.insert(doc.id);
        }
    }
    return indice;
}

std::vector<int> buscar_documentos_por_tags(
    const std::vector<Documento>& catalogo,
    const std::vector<std::string>& tags_consulta) {
    if (catalogo.empty() || tags_consulta.empty()) {
        return {};
    }

    const IndiceInvertido indice = construir_indice(catalogo);
    auto primeiro_it = indice.find(std::string_view{tags_consulta[0]});
    if (primeiro_it == indice.end()) {
        return {};
    }

    std::vector<int> candidatos(primeiro_it->second.begin(), primeiro_it->second.end());
    for (std::size_t i = 1; i < tags_consulta.size() && !candidatos.empty(); ++i) {
        auto it = indice.find(std::string_view{tags_consulta[i]});
        if (it == indice.end()) {
            return {};
        }

        std::vector<int> intersecao;
        std::set_intersection(candidatos.begin(), candidatos.end(),
                              it->second.begin(), it->second.end(),
                              std::back_inserter(intersecao));
        candidatos = std::move(intersecao);
    }

    return candidatos;
}
