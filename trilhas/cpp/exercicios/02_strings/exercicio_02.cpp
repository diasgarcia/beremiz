/*
Exercício 02 — O Papiro Expandido

Enunciado:
Um calígrafo precisa reproduzir um mesmo selo textual várias vezes seguidas
em uma faixa de papiro, inserindo um caractere separador entre cópias
adjacentes (nunca antes da primeira cópia nem depois da última). Implemente a
função repetir_com_separador(texto, vezes, separador), que constrói e devolve
a string resultante de forma eficiente em tempo linear. Se vezes <= 0, devolva
uma string vazia. Se vezes == 1, devolva uma cópia exata de texto (sem
inserir separador). Se texto for vazio e vezes > 1, o resultado conterá apenas
os (vezes - 1) separadores. Trate texto como somente leitura (não modifique a
entrada).

Exemplos:
    repetir_com_separador("ab", 0, '-')     -> ""
    repetir_com_separador("ab", -3, '-')    -> ""
    repetir_com_separador("ab", 1, '-')     -> "ab"
    repetir_com_separador("ab", 3, '-')     -> "ab-ab-ab"
    repetir_com_separador("x", 4, ',')      -> "x,x,x,x"
    repetir_com_separador("", 3, '|')       -> "||"
    repetir_com_separador("   ", 2, '_')    -> "   _   "

Restrições:
    0 <= texto.size() <= 1_000
    -100 <= vezes <= 10_000
    O tamanho total da string gerada não ultrapassa 200_000 caracteres.
    Use reserve() e push_back()/append() para evitar realocações e
    concatenação quadrática (nunca faça resultado = resultado + ... em laço).
    Não modifique a string recebida.
    Modo fundamentos: use laço manual (for/while). Proibido std::accumulate,
    std::transform, std::copy_if, std::count_if, std::max_element,
    std::min_element, std::sort, std::stable_sort, std::unordered_map,
    std::unordered_set, std::map, std::set, <regex> e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * vezes) — proporcional ao tamanho final da string construída.
    Espaço extra: O(n * vezes) — buffer pré-alocado para a string de saída.
*/

#include <cstddef>
#include <string>

std::string repetir_com_separador(const std::string& texto, int vezes, char separador) {
    if (vezes <= 0) {
        return "";
    }

    const std::size_t repeticoes = static_cast<std::size_t>(vezes);
    std::string resultado;
    resultado.reserve(texto.size() * repeticoes + (repeticoes - 1));

    for (std::size_t i = 0; i < repeticoes; ++i) {
        if (i > 0) {
            resultado.push_back(separador);
        }
        resultado.append(texto);
    }

    return resultado;
}
