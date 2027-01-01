#include <string>

#include "beremiz_sdk.hpp"
#include "vida_real/02_strings/pratica_03.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& mensagem,
               const std::string& esperado) {
    const std::string obtido = mascarar_dados_sensiveis(mensagem);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/02_strings/pratica_03.cpp",
        3,
        {"mascarar_dados_sensiveis"},
        "vida_real"
    );

    verificar("string vazia", "", "");
    verificar("apenas espacos", "   ", "   ");
    verificar("sem dados sensiveis", "Evento HTTP 200 em /api/status", "Evento HTTP 200 em /api/status");
    verificar("um email simples",
              "Login de ana.silva@empresa.com ok",
              "Login de a***@empresa.com ok");
    verificar("email com usuario de um caractere",
              "contato x@a.io recebido",
              "contato x***@a.io recebido");
    verificar("um cpf formatado",
              "CPF 123.456.789-01 validado",
              "CPF ***.***.***-01 validado");
    verificar("email e cpf na mesma linha",
              "user joao+tag@sub.dominio.org cpf 000.111.222-33",
              "user j***@sub.dominio.org cpf ***.***.***-33");
    verificar("multiplos emails e cpfs",
              "de a1@ex.com para b2@ex.com ref 111.222.333-44 e 555.666.777-88",
              "de a***@ex.com para b***@ex.com ref ***.***.***-44 e ***.***.***-88");
    verificar("numero parecido mas nao cpf preservado",
              "versao 12.345.678-90 e ip 192.168.0.1",
              "versao 12.345.678-90 e ip 192.168.0.1");
    verificar("arroba sem dominio valido preservada",
              "handle @beremiz sem email",
              "handle @beremiz sem email");

    const std::string original = "cliente bob@site.com";
    std::string entrada = original;
    const std::string res = mascarar_dados_sensiveis(entrada);
    beremiz::resultado(
        "entrada preservada",
        "\"cliente b***@site.com\" | msg: " + beremiz::formatar(original),
        beremiz::formatar(res) + " | msg: " + beremiz::formatar(entrada)
    );

    std::string pequeno;
    pequeno.reserve(1000);
    for (int i = 0; i < 20; ++i) {
        pequeno.append("user ana@ex.com cpf 123.456.789-01 ok; ");
    }
    std::string grande;
    grande.reserve(10000);
    for (int i = 0; i < 200; ++i) {
        grande.append("user ana@ex.com cpf 123.456.789-01 ok; ");
    }
    beremiz::escala("n=1000", 1000, [&pequeno]() { return mascarar_dados_sensiveis(pequeno); });
    beremiz::escala("n=10000", 10000, [&grande]() { return mascarar_dados_sensiveis(grande); });

    beremiz::finalizar();
    return 0;
}
