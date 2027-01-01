/*
Exercício 09 — A Cifra das Duas Estrelas

Enunciado:
Duas mensagens codificadas origem e destino são chamadas de isomórficas quando
cada caractere de origem pode ser substituído de forma consistente por um
caractere de destino para produzir exatamente destino, respeitando uma bijeção
(mapeamento 1-para-1):
- Um caractere de origem deve mapear sempre para o mesmo caractere em destino.
- Dois caracteres distintos de origem não podem mapear para o mesmo caractere
  em destino.
- Um caractere pode mapear para si mesmo.

Implemente a função sao_isomorficas(origem, destino), que devolve true se as
duas strings forem isomórficas e false caso contrário. Strings vazias são
isomórficas entre si.

Exemplos:
    sao_isomorficas("egg", "add")       -> true
    sao_isomorficas("foo", "bar")       -> false
    sao_isomorficas("paper", "title")   -> true
    sao_isomorficas("ab", "aa")         -> false
    sao_isomorficas("aa", "ab")         -> false
    sao_isomorficas("", "")             -> true
    sao_isomorficas("abc", "ab")        -> false

Restrições:
    0 <= origem.size(), destino.size() <= 100_000
    As strings podem conter quaisquer caracteres ASCII.
    Modo fundamentos: valide a bijeção nas duas direções usando dois
    std::unordered_map<char, char>. Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio, onde n = origem.size().
    Espaço extra: O(k), onde k é o tamanho do alfabeto presente.
*/

#include <string>
#include <unordered_map>

bool sao_isomorficas(const std::string& origem, const std::string& destino) {
    if (origem.size() != destino.size()) {
        return false;
    }

    std::unordered_map<char, char> ida;
    std::unordered_map<char, char> volta;

    for (std::size_t i = 0; i < origem.size(); ++i) {
        const char a = origem[i];
        const char b = destino[i];

        if (auto it = ida.find(a); it != ida.end() && it->second != b) {
            return false;
        }
        if (auto it = volta.find(b); it != volta.end() && it->second != a) {
            return false;
        }

        ida[a] = b;
        volta[b] = a;
    }

    return true;
}
