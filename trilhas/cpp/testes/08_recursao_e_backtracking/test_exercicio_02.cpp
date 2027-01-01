#include "beremiz_sdk.hpp"
#include "exercicios/08_recursao_e_backtracking/exercicio_02.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/08_recursao_e_backtracking/exercicio_02.cpp",
        5,
        {"fibonacci_memo", "fibonacci"},
        "fundamentos"
    );

    beremiz::resultado("caso base zero", 0, fibonacci(0));
    beremiz::resultado("caso base um", 1, fibonacci(1));
    beremiz::resultado("n igual a 2", 1, fibonacci(2));
    beremiz::resultado("n igual a 3", 2, fibonacci(3));
    beremiz::resultado("n igual a 4", 3, fibonacci(4));
    beremiz::resultado("n igual a 6", 8, fibonacci(6));
    beremiz::resultado("n igual a 10", 55, fibonacci(10));
    beremiz::resultado("n igual a 20", 6765, fibonacci(20));
    beremiz::resultado("n igual a 30", 832040, fibonacci(30));
    beremiz::resultado("limite int n igual a 45", 1134903170, fibonacci(45));

    beremiz::escala("n=20", 20, []() { return fibonacci(20); });
    beremiz::escala("n=45", 45, []() { return fibonacci(45); });

    beremiz::finalizar();
    return 0;
}
