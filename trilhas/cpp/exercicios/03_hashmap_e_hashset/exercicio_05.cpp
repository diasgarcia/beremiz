/*
Exercício 05 — Boss LeetCode 242: Valid Anagram

Enunciado:
Dadas duas strings s e t, determine se t é um anagrama de s — isto é, se t
contém exatamente os mesmos caracteres que s, com as mesmas frequências, em
qualquer ordem. Implemente a função eh_anagrama(s, t), devolvendo true em caso
positivo e false caso contrário. Duas strings vazias são consideradas anagramas
uma da outra. Não modifique as strings recebidas.

Exemplos:
    eh_anagrama("anagram", "nagaram")   -> true
    eh_anagrama("rat", "car")           -> false
    eh_anagrama("", "")                 -> true
    eh_anagrama("ab", "a")              -> false
    eh_anagrama("aacc", "ccac")         -> false
    eh_anagrama("123!a", "a!321")       -> true

Restrições:
    0 <= s.size(), t.size() <= 100_000
    As strings podem conter quaisquer caracteres ASCII (letras maiúsculas,
    minúsculas, dígitos, espaços e símbolos).
    A comparação diferencia maiúsculas de minúsculas ('A' != 'a').
    Modo fundamentos: use std::unordered_map para contagem genérica de
    frequências. Não use std::sort nem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio, onde n = s.size().
    Espaço extra: O(k), onde k é o número de caracteres distintos em s.
*/

#include <string>
#include <unordered_map>

bool eh_anagrama(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) {
        return false;
    }

    std::unordered_map<char, int> contagem;
    for (char c : s) {
        ++contagem[c];
    }

    for (char c : t) {
        auto it = contagem.find(c);
        if (it == contagem.end() || it->second == 0) {
            return false;
        }
        --it->second;
    }

    return true;
}
