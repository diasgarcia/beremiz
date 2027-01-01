/*
Exercício 06 — A Compressão dos Escribas

Enunciado:
Ao transcrever códigos de sinais luminosos, o escriba percebe que vários
sinais idênticos aparecem repetidos consecutivamente por ruído na transmissão.
Implemente a função compactar_duplicados_consecutivos(texto), que constrói e
devolve uma nova string removendo caracteres duplicados consecutivos — isto é,
cada trecho maximal de caracteres idênticos seguidos é substituído por uma
única ocorrência desse caractere. Repetições separadas por outro caractere
devem ser preservadas. Para uma string vazia, devolva "". Trate texto como
somente leitura (não modifique a entrada).

Exemplos:
    compactar_duplicados_consecutivos("")             -> ""
    compactar_duplicados_consecutivos("a")            -> "a"
    compactar_duplicados_consecutivos("aaaaaa")       -> "a"
    compactar_duplicados_consecutivos("aaabbccca")    -> "abca"
    compactar_duplicados_consecutivos("aAaA")         -> "aAaA"
    compactar_duplicados_consecutivos("   ")          -> " "
    compactar_duplicados_consecutivos("ab!!  cc")     -> "ab! c"

Restrições:
    0 <= texto.size() <= 100_000
    Comparação exata (maiúsculas e minúsculas são caracteres distintos).
    Não modifique a string recebida.
    Modo fundamentos: use laço manual com sentinela ou verificação do último
    caractere gravado (for/while). Proibido std::unique, std::accumulate,
    std::transform, std::copy_if, std::count_if, std::max_element,
    std::min_element, std::sort, std::stable_sort, std::unordered_map,
    std::unordered_set, std::map, std::set, <regex> e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada por texto.
    Espaço extra: O(n) — buffer da string compactada.
*/

#include <string>

std::string compactar_duplicados_consecutivos(const std::string& texto) {
    std::string resultado;
    resultado.reserve(texto.size());

    for (char c : texto) {
        if (resultado.empty() || resultado.back() != c) {
            resultado.push_back(c);
        }
    }

    return resultado;
}
