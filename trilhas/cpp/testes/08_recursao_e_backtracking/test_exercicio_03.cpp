#include "beremiz_sdk.hpp"
#include "exercicios/08_recursao_e_backtracking/exercicio_03.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/08_recursao_e_backtracking/exercicio_03.cpp",
        5,
        {"potencia_rapida"},
        "fundamentos"
    );

    beremiz::resultado("expoente zero base positiva", 1LL, potencia_rapida(5, 0));
    beremiz::resultado("expoente zero base zero", 1LL, potencia_rapida(0, 0));
    beremiz::resultado("base zero expoente positivo", 0LL, potencia_rapida(0, 7));
    beremiz::resultado("expoente um", 9LL, potencia_rapida(9, 1));
    beremiz::resultado("potencia par", 1024LL, potencia_rapida(2, 10));
    beremiz::resultado("potencia impar", 243LL, potencia_rapida(3, 5));
    beremiz::resultado("base negativa expoente impar", -8LL, potencia_rapida(-2, 3));
    beremiz::resultado("base negativa expoente par", 16LL, potencia_rapida(-2, 4));
    beremiz::resultado("base um expoente grande", 1LL, potencia_rapida(1, 1'000'000'000));
    beremiz::resultado("base menos um expoente impar grande", -1LL, potencia_rapida(-1, 999'999'999));
    beremiz::resultado("potencia 2 elevado a 60", 1'152'921'504'606'846'976LL, potencia_rapida(2, 60));

    beremiz::escala("exp=1000", 1000, []() { return potencia_rapida(1, 1000); });
    beremiz::escala("exp=1000000000", 1000000000, []() { return potencia_rapida(1, 1'000'000'000); });

    beremiz::finalizar();
    return 0;
}
