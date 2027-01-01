/*
Exercício 04 — O Inventário das Especiarias

Enunciado:
Um mercador anotou cada venda de especiaria em uma lista de nomes. Implemente
a função palavra_mais_frequente(palavras), que devolve a palavra com maior
número de ocorrências na lista. Em caso de empate na frequência máxima, devolva
a palavra que apareceu primeiro na lista original. Se a lista estiver vazia,
devolva a string vazia "". Não modifique o vetor recebido.

Exemplos:
    palavra_mais_frequente({"canela", "cravo", "canela"})          -> "canela"
    palavra_mais_frequente({"noz", "anis", "noz", "anis"})         -> "noz"
    palavra_mais_frequente({"açafrão"})                            -> "açafrão"
    palavra_mais_frequente({})                                     -> ""
    palavra_mais_frequente({"a", "b", "c", "b", "a", "b"})         -> "b"

Restrições:
    0 <= palavras.size() <= 100_000
    As strings podem conter quaisquer caracteres e inclusive serem vazias.
    Em caso de empate, vence a palavra de menor índice de primeira aparição.
    Não modifique o vetor recebido.
    Modo fundamentos: use std::unordered_map para contagem de frequências em
    tempo linear. Não use std::sort nem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * L) médio, onde n = palavras.size() e L é o tamanho médio das
    palavras.
    Espaço extra: O(u * L), onde u é o número de palavras distintas.
*/

#include <string>
#include <unordered_map>
#include <vector>

std::string palavra_mais_frequente(const std::vector<std::string>& palavras) {
    if (palavras.empty()) {
        return "";
    }

    std::unordered_map<std::string, int> frequencias;
    frequencias.reserve(palavras.size());
    for (const std::string& palavra : palavras) {
        ++frequencias[palavra];
    }

    std::string melhor = palavras[0];
    int maior_contagem = 0;
    for (const std::string& palavra : palavras) {
        const int contagem = frequencias[palavra];
        if (contagem > maior_contagem) {
            maior_contagem = contagem;
            melhor = palavra;
        }
    }

    return melhor;
}
