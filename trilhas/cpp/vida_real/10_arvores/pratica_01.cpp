/*
Prática 01 — Menu Hierárquico Ordenado a partir de Registros Planos

Enunciado:
Bancos relacionais frequentemente armazenam categorias de um catálogo ou menu
como registros planos {id, pai_id, nome}, onde pai_id == 0 indica uma categoria
raiz. Implemente a função construir_caminhos_menu(registros) que reconstrói a
hierarquia e devolve todos os caminhos em pré-ordem no formato
"Raiz/Subcategoria/Item", com os irmãos de cada nível sempre ordenados
alfabeticamente por nome.

Exemplos:
    registros = {
        {2, 1, "Celulares"},
        {1, 0, "Eletronicos"},
        {3, 1, "Audio"},
        {4, 2, "Android"}
    }
    construir_caminhos_menu(registros) ->
        ["Eletronicos", "Eletronicos/Audio", "Eletronicos/Celulares",
         "Eletronicos/Celulares/Android"]

Restrições:
    0 <= registros.size() <= 50_000
    IDs são inteiros positivos únicos; pai_id == 0 representa raiz.
    Não há ciclos nos registros fornecidos; nomes entre irmãos são únicos.
    Modo vida_real: use std::unordered_map e std::map (Red-Black Tree) para
    manter os filhos de cada nó automaticamente ordenados por nome.

Complexidade esperada:
    Tempo: O(n log n) devido à ordenação dos filhos em std::map.
    Espaço extra: O(n) para o índice de filhos e lista de saída.
*/

#include <map>
#include <string>
#include <unordered_map>
#include <vector>

struct CategoriaRegistro {
    int id;
    int pai_id;
    std::string nome;
};

using MapaFilhos = std::unordered_map<int, std::map<std::string, int>>;

void coletar_caminhos(int pai_id,
                      const std::string& prefixo,
                      const MapaFilhos& filhos,
                      std::vector<std::string>& saida) {
    const auto it = filhos.find(pai_id);
    if (it == filhos.end()) {
        return;
    }
    for (const auto& [nome, id] : it->second) {
        const std::string caminho = prefixo.empty() ? nome : prefixo + "/" + nome;
        saida.push_back(caminho);
        coletar_caminhos(id, caminho, filhos, saida);
    }
}

std::vector<std::string> construir_caminhos_menu(
    const std::vector<CategoriaRegistro>& registros) {
    MapaFilhos filhos;
    for (const auto& reg : registros) {
        filhos[reg.pai_id][reg.nome] = reg.id;
    }

    std::vector<std::string> saida;
    saida.reserve(registros.size());
    coletar_caminhos(0, "", filhos, saida);
    return saida;
}
