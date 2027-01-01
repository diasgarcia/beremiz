#include <string>

#include "beremiz_sdk.hpp"
#include "vida_real/02_strings/pratica_02.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& linha,
               const EntradaLog& esperado) {
    const EntradaLog obtido = parsear_linha_log(linha);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/02_strings/pratica_02.cpp",
        8,
        {"parsear_linha_log"},
        "vida_real"
    );

    const EntradaLog invalido{false, "", "", ""};

    verificar("string vazia", "", invalido);
    verificar("apenas espacos", "    ", invalido);
    verificar("linha valida padrao ERROR",
              "[2026-04-10T12:30:00Z] [ERROR] Falha ao conectar",
              {true, "2026-04-10T12:30:00Z", "ERROR", "Falha ao conectar"});
    verificar("mensagem contendo colchetes internos",
              "[2026-04-10] [INFO] usuario [id=42] logou",
              {true, "2026-04-10", "INFO", "usuario [id=42] logou"});
    verificar("mensagem vazia apos espaco",
              "[2026-04-10] [WARN] ",
              {true, "2026-04-10", "WARN", ""});
    verificar("timestamp vazio invalido", "[] [INFO] mensagem", invalido);
    verificar("nivel vazio invalido", "[2026-04-10] [] mensagem", invalido);
    verificar("sem colchete inicial invalido", "2026-04-10] [INFO] msg", invalido);
    verificar("sem separador entre blocos invalido", "[2026-04-10][INFO] msg", invalido);
    verificar("sem espaco apos nivel invalido", "[2026-04-10] [INFO]", invalido);
    verificar("mensagem com espacos multiplos preservados",
              "[ts] [DEBUG]   a   b  ",
              {true, "ts", "DEBUG", "  a   b  "});

    const std::string original = "[2026-04-10] [INFO] ok";
    std::string entrada = original;
    const EntradaLog res = parsear_linha_log(entrada);
    beremiz::resultado(
        "entrada preservada",
        "INFO | linha: " + beremiz::formatar(original),
        res.nivel + " | linha: " + beremiz::formatar(entrada)
    );

    const std::string pequeno = "[2026-04-10T12:30:00Z] [INFO] " + std::string(2000, 'x');
    const std::string grande = "[2026-04-10T12:30:00Z] [INFO] " + std::string(20000, 'x');
    beremiz::escala("n=2000", 2000, [&pequeno]() { return parsear_linha_log(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return parsear_linha_log(grande); });

    beremiz::finalizar();
    return 0;
}
