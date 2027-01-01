#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_04.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& texto,
               char inicio,
               char fim,
               const std::string& esperado) {
    const std::string obtido = extrair_entre_marcadores(texto, inicio, fim);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_04.cpp",
        6,
        {"extrair_entre_marcadores"},
        "fundamentos"
    );

    verificar("string vazia", "", '[', ']', "");
    verificar("unico caractere igual a inicio", "[", '[', ']', "");
    verificar("marcadores nas bordas", "[bagda]", '[', ']', "bagda");
    verificar("marcadores no meio", "prefixo[ouro]sufixo", '[', ']', "ouro");
    verificar("multiplos pares extrai o primeiro", "[um][dois]", '[', ']', "um");
    verificar("conteudo vazio entre marcadores", "abc[]def", '[', ']', "");
    verificar("marcadores em ordem invertida", "]invertido[", '[', ']', "");
    verificar("marcador fim ausente", "aberto[sem fechar", '[', ']', "");
    verificar("marcador inicio ausente", "sem abrir]", '[', ']', "");
    verificar("marcador inicio igual ao fim", "a|segredo|b", '|', '|', "segredo");
    verificar("marcadores iguais com apenas uma ocorrencia", "a|so_um", '|', '|', "");
    verificar("espacos e pontuacao preservados", "x(  A, B! )y", '(', ')', "  A, B! ");

    const std::string original = "tag<valor>fim";
    std::string entrada = original;
    const std::string fatia = extrair_entre_marcadores(entrada, '<', '>');
    beremiz::resultado(
        "entrada preservada",
        "\"valor\" | texto: " + beremiz::formatar(original),
        beremiz::formatar(fatia) + " | texto: " + beremiz::formatar(entrada)
    );

    std::string pequeno(2000, 'a');
    pequeno[100] = '[';
    pequeno[1900] = ']';
    std::string grande(20000, 'a');
    grande[100] = '[';
    grande[19900] = ']';
    beremiz::escala("n=2000", 2000, [&pequeno]() { return extrair_entre_marcadores(pequeno, '[', ']'); });
    beremiz::escala("n=20000", 20000, [&grande]() { return extrair_entre_marcadores(grande, '[', ']'); });

    beremiz::finalizar();
    return 0;
}
