/*
Exercício 10 — Agrupamento por Assinatura de Dígitos

Enunciado:
Um sistema de controle de cargas identifica lotes por códigos compostos apenas
por dígitos ('0' a '9'). Dois códigos pertencem à mesma família quando possuem
exatamente os mesmos dígitos nas mesmas quantidades, independentemente da ordem
(por exemplo, "120", "021" e "210"). Implemente a função
agrupar_por_assinatura_digitos(codigos), que agrupa todos os códigos da mesma
família em um vetor de grupos. Para que a saída seja determinística sem
ordenação, os grupos devem aparecer na ordem da primeira ocorrência de cada
família na entrada, e os códigos dentro de cada grupo devem preservar a ordem
original de entrada. Não modifique o vetor recebido.

Exemplos:
    agrupar_por_assinatura_digitos({"120", "34", "021", "43", "210"})
        -> {{"120", "021", "210"}, {"34", "43"}}
    agrupar_por_assinatura_digitos({})          -> {}
    agrupar_por_assinatura_digitos({"007"})     -> {{"007"}}
    agrupar_por_assinatura_digitos({"11", "1"}) -> {{"11"}, {"1"}}

Restrições:
    0 <= codigos.size() <= 50_000
    Cada código contém apenas caracteres '0'..'9' (podendo ser string vazia "").
    A chave canônica deve usar separador explícito entre contagens para evitar
    colisões entre contagens com múltiplos dígitos (ex.: 11 vs 1 e 1).
    Modo fundamentos: construa uma chave canônica de frequência de 10 dígitos
    e agrupe com std::unordered_map. Não use std::sort nem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * k) médio, onde n = codigos.size() e k é o tamanho médio dos
    códigos.
    Espaço extra: O(n * k) para armazenar grupos e chaves.
*/

#include <array>
#include <string>
#include <unordered_map>
#include <vector>

std::string assinatura_digitos(const std::string& codigo) {
    std::array<int, 10> contagem{};
    for (char c : codigo) {
        ++contagem[static_cast<std::size_t>(c - '0')];
    }

    std::string chave;
    chave.reserve(30);
    for (int qtd : contagem) {
        chave.push_back('#');
        chave += std::to_string(qtd);
    }
    return chave;
}

std::vector<std::vector<std::string>> agrupar_por_assinatura_digitos(
    const std::vector<std::string>& codigos) {
    std::vector<std::vector<std::string>> grupos;
    std::unordered_map<std::string, std::size_t> indice_grupo;
    indice_grupo.reserve(codigos.size());

    for (const std::string& codigo : codigos) {
        const std::string chave = assinatura_digitos(codigo);
        auto [it, inserido] = indice_grupo.try_emplace(chave, grupos.size());
        if (inserido) {
            grupos.emplace_back();
        }
        grupos[it->second].push_back(codigo);
    }

    return grupos;
}
