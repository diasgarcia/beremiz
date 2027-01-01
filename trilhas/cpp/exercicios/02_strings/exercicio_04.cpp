/*
Exercício 04 — O Selo Oculto no Pergaminho

Enunciado:
Mensagens cifradas de uma caravana trazem uma palavra-chave escondida entre
um caractere marcador de início e um caractere marcador de fim. Implemente a
função extrair_entre_marcadores(texto, inicio, fim), que localiza manualmente
a primeira ocorrência do caractere inicio em texto e, a partir da posição
imediatamente seguinte, localiza a primeira ocorrência do caractere fim,
devolvendo a substring estritamente contida entre eles (sem incluir os
marcadores). Se inicio não aparecer, ou se fim não aparecer depois de inicio,
devolva uma string vazia. Trate texto como somente leitura (não modifique a
entrada).

Exemplos:
    extrair_entre_marcadores("", '[', ']')                  -> ""
    extrair_entre_marcadores("[bagda]", '[', ']')           -> "bagda"
    extrair_entre_marcadores("prefixo[ouro]sufixo", '[', ']') -> "ouro"
    extrair_entre_marcadores("[a][b]", '[', ']')            -> "a"
    extrair_entre_marcadores("[]", '[', ']')                -> ""
    extrair_entre_marcadores("]invertido[", '[', ']')       -> ""
    extrair_entre_marcadores("sem fim [aberto", '[', ']')   -> ""
    extrair_entre_marcadores("a|meio|b", '|', '|')          -> "meio"

Restrições:
    0 <= texto.size() <= 100_000
    inicio e fim podem ser o mesmo caractere (ex.: '|' e '|').
    Localize os índices e construa a fatia manualmente com laços (evite
    std::string::find e std::string::substr neste exercício de fundamentos).
    Não modifique a string recebida.
    Modo fundamentos: use laços manuais (for/while). Proibido std::accumulate,
    std::transform, std::copy_if, std::count_if, std::max_element,
    std::min_element, std::sort, std::stable_sort, std::unordered_map,
    std::unordered_set, std::map, std::set, <regex> e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — percurso linear de busca dos marcadores e cópia da fatia.
    Espaço extra: O(k) — tamanho k da fatia extraída (no pior caso O(n)).
*/

#include <cstddef>
#include <string>

namespace {

std::size_t buscar_caractere(const std::string& texto, std::size_t a_partir, char alvo) {
    for (std::size_t i = a_partir; i < texto.size(); ++i) {
        if (texto[i] == alvo) {
            return i;
        }
    }
    return texto.size();
}

}  // namespace

std::string extrair_entre_marcadores(const std::string& texto, char inicio, char fim) {
    const std::size_t pos_inicio = buscar_caractere(texto, 0, inicio);
    if (pos_inicio == texto.size()) {
        return "";
    }

    const std::size_t pos_fim = buscar_caractere(texto, pos_inicio + 1, fim);
    if (pos_fim == texto.size()) {
        return "";
    }

    std::string fatia;
    fatia.reserve(pos_fim - pos_inicio - 1);
    for (std::size_t i = pos_inicio + 1; i < pos_fim; ++i) {
        fatia.push_back(texto[i]);
    }

    return fatia;
}
