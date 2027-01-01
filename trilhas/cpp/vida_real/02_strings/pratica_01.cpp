/*
Prática 01 — Gerador de Slug de URL

Enunciado:
Em um sistema de publicação de artigos (CMS), todo título precisa ser
convertido em um slug limpo para compor URLs amigáveis. Implemente a função
gerar_slug_url(titulo), que recebe uma std::string_view ASCII e devolve uma
std::string seguindo as regras abaixo:
    1. Converta todas as letras maiúsculas ASCII ('A'..'Z') para minúsculas.
    2. Substitua cada sequência maximal de caracteres não alfanuméricos
       (qualquer caractere fora de 'a'..'z' e '0'..'9') por um único hífen '-'.
    3. Remova eventuais hífens extras no início e no fim do resultado.
Se o título estiver vazio ou não contiver nenhum caractere alfanumérico,
devolva "".

Exemplos:
    gerar_slug_url("")                               -> ""
    gerar_slug_url("   !!!   ")                      -> ""
    gerar_slug_url("Beremiz")                        -> "beremiz"
    gerar_slug_url("Guia C++20: Strings & Views!")   -> "guia-c-20-strings-views"
    gerar_slug_url("  Ola,   Mundo!!  ")             -> "ola-mundo"
    gerar_slug_url("---123---")                      -> "123"
    gerar_slug_url("a_b__c---d")                     -> "a-b-c-d"

Restrições:
    0 <= titulo.size() <= 50_000
    Todos os caracteres pertencem à tabela ASCII.
    Modo vida_real: recomenda-se o uso idiomático da STL C++20
    (std::string_view, std::ranges::transform com unsigned char para
    std::tolower, std::regex_replace com static const std::regex e
    find_first_not_of / find_last_not_of).

Complexidade esperada:
    Tempo: O(n) — conversão linear, substituição por regex pré-compilada e
    trim de bordas.
    Espaço extra: O(n) — buffers das strings intermediária e final.
*/

#include <algorithm>
#include <cctype>
#include <regex>
#include <string>
#include <string_view>

std::string gerar_slug_url(std::string_view titulo) {
    std::string normalizado(titulo);
    std::ranges::transform(normalizado, normalizado.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });

    static const std::regex nao_alfanumerico("[^a-z0-9]+");
    const std::string com_hifens = std::regex_replace(normalizado, nao_alfanumerico, "-");

    const std::size_t inicio = com_hifens.find_first_not_of('-');
    if (inicio == std::string::npos) {
        return "";
    }
    const std::size_t fim = com_hifens.find_last_not_of('-');
    return com_hifens.substr(inicio, fim - inicio + 1);
}
