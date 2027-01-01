#include <cstddef>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_10.cpp"

namespace {

void verificar(const std::string& caso,
               std::vector<char> entrada,
               const std::vector<char>& esperado) {
    reverse_string(entrada);
    beremiz::resultado(caso, esperado, entrada);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_10.cpp",
        4,
        {"reverse_string"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, {});
    verificar("um caractere", {'a'}, {'a'});
    verificar("dois caracteres diferentes", {'a', 'b'}, {'b', 'a'});
    verificar("dois caracteres iguais", {'z', 'z'}, {'z', 'z'});
    verificar("palavra impar hello",
              {'h', 'e', 'l', 'l', 'o'},
              {'o', 'l', 'l', 'e', 'h'});
    verificar("palavra par com maiuscula Hannah",
              {'H', 'a', 'n', 'n', 'a', 'h'},
              {'h', 'a', 'n', 'n', 'a', 'H'});
    verificar("palindromo exato",
              {'a', 'r', 'a', 'r', 'a'},
              {'a', 'r', 'a', 'r', 'a'});
    verificar("apenas espacos", {' ', ' ', ' '}, {' ', ' ', ' '});
    verificar("pontuacao espacos e digitos",
              {'1', '!', ' ', 'A', '?'},
              {'?', 'A', ' ', '!', '1'});
    verificar("todos caracteres iguais",
              {'x', 'x', 'x', 'x', 'x'},
              {'x', 'x', 'x', 'x', 'x'});

    std::vector<char> dupla = {'b', 'e', 'r', 'e', 'm', 'i', 'z'};
    const std::vector<char> original = dupla;
    reverse_string(dupla);
    reverse_string(dupla);
    beremiz::resultado("dupla inversao restaura original", original, dupla);

    std::vector<char> pequeno(2000);
    std::vector<char> grande(20000);
    for (std::size_t i = 0; i < pequeno.size(); ++i) {
        pequeno[i] = static_cast<char>('a' + (i % 26));
    }
    for (std::size_t i = 0; i < grande.size(); ++i) {
        grande[i] = static_cast<char>('a' + (i % 26));
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() {
        std::vector<char> copia = pequeno;
        reverse_string(copia);
        beremiz::nao_otimizar(copia);
    });
    beremiz::escala("n=20000", 20000, [&grande]() {
        std::vector<char> copia = grande;
        reverse_string(copia);
        beremiz::nao_otimizar(copia);
    });

    beremiz::finalizar();
    return 0;
}
