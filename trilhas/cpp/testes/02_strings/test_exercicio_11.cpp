#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_11.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& haystack,
               const std::string& needle,
               int esperado) {
    const int obtido = str_str(haystack, needle);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_11.cpp",
        9,
        {"str_str"},
        "fundamentos"
    );

    verificar("needle vazio devolve zero", "abc", "", 0);
    verificar("ambos vazios devolve zero", "", "", 0);
    verificar("haystack vazio needle nao vazio", "", "a", -1);
    verificar("needle maior que haystack", "ab", "abc", -1);
    verificar("match no inicio com repeticao depois", "sadbutsad", "sad", 0);
    verificar("sem match", "leetcode", "leeto", -1);
    verificar("match no meio", "hello", "ll", 2);
    verificar("match no fim", "caravana", "vana", 4);
    verificar("match apos falso prefixo mississippi", "mississippi", "issip", 4);
    verificar("strings identicas", "beremiz", "beremiz", 0);
    verificar("um caractere encontrado", "a", "a", 0);
    verificar("maiuscula e minuscula diferem", "Bagda", "bag", -1);
    verificar("espacos e pontuacao", "  ola, mundo! ", ", mundo!", 5);

    const std::string orig_h = "algoritmo";
    const std::string orig_n = "ritmo";
    std::string in_h = orig_h;
    std::string in_n = orig_n;
    const int pos = str_str(in_h, in_n);
    beremiz::resultado(
        "entradas preservadas",
        "4 | h: " + beremiz::formatar(orig_h) + " | n: " + beremiz::formatar(orig_n),
        std::to_string(pos) + " | h: " + beremiz::formatar(in_h) + " | n: " + beremiz::formatar(in_n)
    );

    std::string h_pequeno(2000, 'a');
    h_pequeno.append("bcdef");
    std::string h_grande(20000, 'a');
    h_grande.append("bcdef");
    const std::string alvo = "bcdef";
    beremiz::escala("n=2000", 2000, [&h_pequeno, &alvo]() { return str_str(h_pequeno, alvo); });
    beremiz::escala("n=20000", 20000, [&h_grande, &alvo]() { return str_str(h_grande, alvo); });

    beremiz::finalizar();
    return 0;
}
