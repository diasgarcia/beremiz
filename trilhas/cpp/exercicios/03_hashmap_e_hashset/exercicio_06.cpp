/*
Exercício 06 — O Primeiro Mensageiro Solitário

Enunciado:
Em um pergaminho codificado por caracteres, precisamos localizar o primeiro
caractere que não se repete em nenhuma outra posição do texto. Implemente a
função primeiro_indice_unico(texto), que devolve o índice (base 0) do primeiro
caractere com frequência exatamente igual a 1. Se todos os caracteres se
repetirem ou se o texto for vazio, devolva -1. Não modifique a string recebida.

Exemplos:
    primeiro_indice_unico("beremiz")        -> 0
    primeiro_indice_unico("loveleetcode")   -> 2
    primeiro_indice_unico("aabb")           -> -1
    primeiro_indice_unico("")               -> -1
    primeiro_indice_unico("x")              -> 0
    primeiro_indice_unico("aabbc")          -> 4

Restrições:
    0 <= texto.size() <= 100_000
    A string pode conter quaisquer caracteres ASCII, diferenciando maiúsculas
    de minúsculas.
    Modo fundamentos: combine duas passagens (contagem em std::unordered_map +
    varredura na ordem original). Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio, onde n = texto.size().
    Espaço extra: O(k), onde k é o número de caracteres distintos.
*/

#include <string>
#include <unordered_map>

int primeiro_indice_unico(const std::string& texto) {
    std::unordered_map<char, int> frequencias;
    for (char c : texto) {
        ++frequencias[c];
    }

    for (std::size_t i = 0; i < texto.size(); ++i) {
        if (frequencias[texto[i]] == 1) {
            return static_cast<int>(i);
        }
    }

    return -1;
}
