/*
Prática 02 — Parser de Linha de Log Estruturado

Enunciado:
Um coletor de logs processa linhas no formato padronizado:
    [TIMESTAMP] [NIVEL] MENSAGEM
Por exemplo:
    [2026-04-10T12:30:00Z] [ERROR] Falha ao conectar no banco

Implemente a função parsear_linha_log(linha), que recebe uma std::string_view
e devolve uma struct EntradaLog contendo:
    - valido: true se a linha obedecer exatamente ao formato acima (com
      timestamp e nível não vazios e separados por "] [" e seguido de "] ");
      false caso contrário;
    - timestamp: texto interno do primeiro par de colchetes ("" se inválido);
    - nivel: texto interno do segundo par de colchetes ("" se inválido);
    - mensagem: todo o conteúdo após "] " (pode estar vazio ou conter novos
      colchetes e espaços; "" se inválido).

Exemplos:
    parsear_linha_log("[2026-04-10T12:30:00Z] [ERROR] Falha")
        -> {true, "2026-04-10T12:30:00Z", "ERROR", "Falha"}
    parsear_linha_log("[2026-04-10] [INFO] usuario [id=42] logou")
        -> {true, "2026-04-10", "INFO", "usuario [id=42] logou"}
    parsear_linha_log("[2026-04-10] [WARN] ")
        -> {true, "2026-04-10", "WARN", ""}
    parsear_linha_log("linha malformada")
        -> {false, "", "", ""}
    parsear_linha_log("[] [INFO] sem timestamp")
        -> {false, "", "", ""}

Restrições:
    0 <= linha.size() <= 100_000
    Evite cópias desnecessárias durante o parsing usando std::string_view
    (starts_with, find, substr) e construa as std::string apenas ao montar
    o retorno válido.
    Modo vida_real: recomenda-se o uso idiomático da STL C++20
    (std::string_view::starts_with, find, substr).

Complexidade esperada:
    Tempo: O(n) — buscas lineares em std::string_view e cópia única dos campos.
    Espaço extra: O(n) — apenas as strings dos campos retornados.
*/

#include <cstddef>
#include <ostream>
#include <string>
#include <string_view>

struct EntradaLog {
    bool valido;
    std::string timestamp;
    std::string nivel;
    std::string mensagem;

    bool operator==(const EntradaLog&) const = default;
};

inline std::ostream& operator<<(std::ostream& os, const EntradaLog& e) {
    return os << "{valido=" << (e.valido ? "true" : "false")
              << ", ts=\"" << e.timestamp
              << "\", nivel=\"" << e.nivel
              << "\", msg=\"" << e.mensagem << "\"}";
}

EntradaLog parsear_linha_log(std::string_view linha) {
    if (!linha.starts_with('[')) {
        return EntradaLog{false, "", "", ""};
    }

    const std::size_t sep_meio = linha.find("] [", 1);
    if (sep_meio == std::string_view::npos || sep_meio == 1) {
        return EntradaLog{false, "", "", ""};
    }

    const std::size_t inicio_nivel = sep_meio + 3;
    const std::size_t fim_nivel = linha.find("] ", inicio_nivel);
    if (fim_nivel == std::string_view::npos || fim_nivel == inicio_nivel) {
        return EntradaLog{false, "", "", ""};
    }

    const std::string_view ts = linha.substr(1, sep_meio - 1);
    const std::string_view nivel = linha.substr(inicio_nivel, fim_nivel - inicio_nivel);
    const std::string_view msg = linha.substr(fim_nivel + 2);

    return EntradaLog{true, std::string(ts), std::string(nivel), std::string(msg)};
}
