#include "beremiz_sdk.hpp"
#include "exercicios/08_recursao_e_backtracking/exercicio_01.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/08_recursao_e_backtracking/exercicio_01.cpp",
        5,
        {"somar_digitos_recursivo"},
        "fundamentos"
    );

    beremiz::resultado("caso base zero", 0, somar_digitos_recursivo(0));
    beremiz::resultado("unico digito positivo", 7, somar_digitos_recursivo(7));
    beremiz::resultado("unico digito negativo", 9, somar_digitos_recursivo(-9));
    beremiz::resultado("dois digitos", 5, somar_digitos_recursivo(23));
    beremiz::resultado("numero comum", 10, somar_digitos_recursivo(1234));
    beremiz::resultado("numero negativo com zeros", 14, somar_digitos_recursivo(-905));
    beremiz::resultado("potencia de dez", 1, somar_digitos_recursivo(1'000'000));
    beremiz::resultado("todos digitos iguais", 81, somar_digitos_recursivo(999'999'999));
    beremiz::resultado("valor grande 18 digitos", 45, somar_digitos_recursivo(123'456'789'000'000'000LL));
    beremiz::resultado("valor grande maximo nove", 162, somar_digitos_recursivo(999'999'999'999'999'999LL));

    beremiz::escala("digitos=6", 6, []() { return somar_digitos_recursivo(987654LL); });
    beremiz::escala("digitos=18", 18, []() { return somar_digitos_recursivo(987'654'321'987'654'321LL); });

    beremiz::finalizar();
    return 0;
}
