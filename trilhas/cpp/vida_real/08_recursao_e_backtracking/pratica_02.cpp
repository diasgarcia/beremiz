/*
Prática 02 — Gerador de Variantes de Catálogo de Produtos

Enunciado:
Um e-commerce representa os atributos configuráveis de um produto como uma
lista de grupos de opções (por exemplo, cores, tamanhos e voltagens).
Implemente expandir_camada(atuais, opcoes) e gerar_variantes_produto(atributos)
para produzir todas as combinações de produto cartesiano unidas por "-",
mantendo a ordem natural dos grupos e opções. Se a lista de atributos estiver
vazia ou qualquer grupo interno estiver vazio, retorne um vetor vazio.

Exemplos:
    gerar_variantes_produto({{"azul", "preto"}, {"P", "M"}})
        -> {"azul-P", "azul-M", "preto-P", "preto-M"}
    gerar_variantes_produto({{"110V", "220V"}})
        -> {"110V", "220V"}
    gerar_variantes_produto({{"azul"}, {}})
        -> {}
    gerar_variantes_produto({})
        -> {}

Restrições:
    0 <= atributos.size() <= 10
    Não modifique a entrada recebida.
    Modo vida_real: use construção iterativa camada a camada com std::vector,
    reserve() e std::move para evitar recursão desnecessária e realocações.

Complexidade esperada:
    Tempo: O(P * S), onde P é o produto dos tamanhos dos grupos e S o comprimento
    médio da variante.
    Espaço extra: O(P * S) para armazenar o catálogo gerado.
*/

#include <string>
#include <utility>
#include <vector>

std::vector<std::string> expandir_camada(const std::vector<std::string>& atuais,
                                         const std::vector<std::string>& opcoes) {
    std::vector<std::string> proximo;
    proximo.reserve(atuais.size() * opcoes.size());

    for (const std::string& prefixo : atuais) {
        for (const std::string& opcao : opcoes) {
            if (prefixo.empty()) {
                proximo.push_back(opcao);
            } else {
                proximo.push_back(prefixo + "-" + opcao);
            }
        }
    }

    return proximo;
}

std::vector<std::string> gerar_variantes_produto(
    const std::vector<std::vector<std::string>>& atributos
) {
    if (atributos.empty()) {
        return {};
    }

    std::vector<std::string> variantes = {""};
    for (const auto& grupo : atributos) {
        if (grupo.empty()) {
            return {};
        }
        variantes = expandir_camada(variantes, grupo);
    }

    return variantes;
}
