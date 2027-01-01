/*
Exercício 06 — Clone Graph (LeetCode 133)

Enunciado:
Dado um ponteiro para um nó de um grafo conexo não-direcionado onde cada nó
armazena um inteiro val e um std::vector<GraphNode*> neighbors, implemente a
função clonar_grafo(no) que retorna uma cópia profunda (deep copy) de todo o
grafo alcançável a partir de no. Nenhum ponteiro do grafo clonado deve apontar
para nós do grafo original. Para entrada nullptr, retorne nullptr.

Exemplos:
    clonar_grafo(nullptr)                 -> nullptr
    clonar_grafo(nó isolado 1)            -> novo nó 1 sem vizinhos
    clonar_grafo(ciclo 1-2-3-4-1)         -> novo grafo com mesma topologia

Restrições:
    0 <= número de nós <= 10_000
    O grafo pode conter ciclos e auto-laços.
    Aloque cada nó clonado com new GraphNode(val); o chamador libera a memória
    do grafo clonado.
    Não modifique o grafo original.
    Modo fundamentos: use BFS ou DFS com std::unordered_map de nó original para
    nó clonado; sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(V + E) — visita cada nó e cada aresta uma única vez.
    Espaço extra: O(V) para o mapa de clones e fila da BFS.
*/

#include <queue>
#include <unordered_map>
#include <vector>

struct GraphNode {
    int val;
    std::vector<GraphNode*> neighbors;

    explicit GraphNode(int v) : val(v) {}
};

GraphNode* clonar_grafo(const GraphNode* no) {
    if (no == nullptr) {
        return nullptr;
    }

    std::unordered_map<const GraphNode*, GraphNode*> clones;
    std::queue<const GraphNode*> fila;

    clones[no] = new GraphNode(no->val);
    fila.push(no);

    while (!fila.empty()) {
        const GraphNode* atual = fila.front();
        fila.pop();
        GraphNode* copia_atual = clones[atual];

        for (const GraphNode* viz : atual->neighbors) {
            if (clones.find(viz) == clones.end()) {
                clones[viz] = new GraphNode(viz->val);
                fila.push(viz);
            }
            copia_atual->neighbors.push_back(clones[viz]);
        }
    }

    return clones[no];
}
