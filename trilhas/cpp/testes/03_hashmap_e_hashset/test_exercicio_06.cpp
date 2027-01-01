#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_06.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& texto,
               int esperado) {
    const int obtido = primeiro_indice_unico(texto);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_06.cpp",
        6,
        {"primeiro_indice_unico"},
        "fundamentos"
    );

    verificar("string vazia", "", -1);
    verificar("unico caractere", "x", 0);
    verificar("unico no inicio", "beremiz", 0);
    verificar("unico no meio", "loveleetcode", 2);
    verificar("unico no fim", "aabbc", 4);
    verificar("todos repetidos", "aabb", -1);
    verificar("todos iguais", "zzzzz", -1);
    verificar("diferencia maiusculas e minusculas", "AaBbC", 0);
    verificar("espacos e digitos", "11 223", 2);
    verificar("repeticao distante", "abcba", 2);

    std::string pequeno(2000, 'a');
    pequeno[1999] = 'z';
    std::string grande(20000, 'a');
    grande[19999] = 'z';
    beremiz::escala("n=2000", 2000, [&]() { return primeiro_indice_unico(pequeno); });
    beremiz::escala("n=20000", 20000, [&]() { return primeiro_indice_unico(grande); });

    beremiz::finalizar();
    return 0;
}
