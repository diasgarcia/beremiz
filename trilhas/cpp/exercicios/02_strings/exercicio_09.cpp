/*
Exercício 09 — O Pergaminho Aparado

Enunciado:
Antes de catalogar títulos de manuscritos, o arquivista precisa limpar espaços
em branco desnecessários: remover todos os espaços em branco (' ', '\t', '\n')
no início e no fim do texto e reduzir qualquer sequência de múltiplos espaços
em branco entre palavras a um único caractere espaço (' '). Implemente a função
aparar_e_normalizar_espacos(texto), que devolve a string limpa sem alterar a
string original. Se o texto for vazio ou contiver apenas espaços em branco,
devolva "".

Exemplos:
    aparar_e_normalizar_espacos("")                        -> ""
    aparar_e_normalizar_espacos("     ")                   -> ""
    aparar_e_normalizar_espacos("  bagda  ")               -> "bagda"
    aparar_e_normalizar_espacos("  ola   mundo  ")         -> "ola mundo"
    aparar_e_normalizar_espacos("um\t\tdois\n  tres")      -> "um dois tres"
    aparar_e_normalizar_espacos("a")                       -> "a"
    aparar_e_normalizar_espacos("A,   B!  C?")             -> "A, B! C?"

Restrições:
    0 <= texto.size() <= 100_000
    Considere como espaço em branco apenas ' ', '\t' e '\n'.
    Preserve maiúsculas, minúsculas, dígitos e pontuação exatamente como estão.
    Não modifique a string recebida.
    Modo fundamentos: use laço manual (for/while). Proibido <regex>,
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada sobre texto.
    Espaço extra: O(n) — buffer da string normalizada.
*/

#include <string>

namespace {

bool eh_espaco_branco(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

}  // namespace

std::string aparar_e_normalizar_espacos(const std::string& texto) {
    std::string resultado;
    resultado.reserve(texto.size());
    bool espaco_pendente = false;

    for (char c : texto) {
        if (eh_espaco_branco(c)) {
            if (!resultado.empty()) {
                espaco_pendente = true;
            }
        } else {
            if (espaco_pendente) {
                resultado.push_back(' ');
                espaco_pendente = false;
            }
            resultado.push_back(c);
        }
    }

    return resultado;
}
