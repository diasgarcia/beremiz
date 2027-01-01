/*
Prática 03 — Mascaramento de Dados Sensíveis em Logs

Enunciado:
Antes de gravar eventos em logs de auditoria, um filtro de conformidade deve
mascarar informações pessoais sensíveis (PII) presentes no texto:
    1. Endereços de e-mail ASCII (usuario@dominio.ext): mantenha apenas o
       primeiro caractere da parte local seguido de "***@" e preserve o
       domínio completo (ex.: "ana.silva@empresa.com" -> "a***@empresa.com",
       "x@a.io" -> "x***@a.io").
    2. Números de CPF no formato exato DDD.DDD.DDD-DD: substitua os nove
       primeiros dígitos por asteriscos mantendo apenas os dois dígitos
       verificadores finais (ex.: "123.456.789-01" -> "***.***.***-01").
Implemente a função mascarar_dados_sensiveis(mensagem), que recebe uma
std::string_view e devolve uma nova std::string com todas as ocorrências
mascaradas. Textos sem dados sensíveis devem ser devolvidos intactos.

Exemplos:
    mascarar_dados_sensiveis("")
        -> ""
    mascarar_dados_sensiveis("Login de ana.silva@empresa.com ok")
        -> "Login de a***@empresa.com ok"
    mascarar_dados_sensiveis("CPF 123.456.789-01 aprovado")
        -> "CPF ***.***.***-01 aprovado"
    mascarar_dados_sensiveis("user x@a.io cpf 000.111.222-33")
        -> "user x***@a.io cpf ***.***.***-33"
    mascarar_dados_sensiveis("Evento sem PII: codigo 404")
        -> "Evento sem PII: codigo 404"

Restrições:
    0 <= mensagem.size() <= 50_000
    Todos os caracteres pertencem à tabela ASCII.
    Modo vida_real: recomenda-se o uso idiomático da STL C++20 (<regex> com
    expressões regulares static const e std::regex_replace com grupos de
    captura).

Complexidade esperada:
    Tempo: O(n) — duas passadas de std::regex_replace com padrões
    pré-compilados.
    Espaço extra: O(n) — string de saída mascarada.
*/

#include <regex>
#include <string>
#include <string_view>

std::string mascarar_dados_sensiveis(std::string_view mensagem) {
    static const std::regex re_email(
        R"(([A-Za-z0-9._%+-])[A-Za-z0-9._%+-]*(@[A-Za-z0-9.-]+\.[A-Za-z]{2,}))"
    );
    static const std::regex re_cpf(
        R"(\b[0-9]{3}\.[0-9]{3}\.[0-9]{3}-([0-9]{2})\b)"
    );

    std::string resultado(mensagem);
    resultado = std::regex_replace(resultado, re_email, "$1***$2");
    resultado = std::regex_replace(resultado, re_cpf, "***.***.***-$1");
    return resultado;
}
