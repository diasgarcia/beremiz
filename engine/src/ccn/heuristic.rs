use std::collections::{HashMap, HashSet};

use crate::pack::ConfigCcnHeuristico;

/// Analisador léxico universal (Tier 2 fallback) para qualquer linguagem sem gramática tree-sitter
/// embutida (ex.: AWK, Lua, Elixir, Zig, Haskell, COBOL).
/// Remove comentários e strings, localiza o bloco da função pelo nome e conta palavras/operadores de decisão.
pub fn calcular_ccn_heuristico(
    codigo: &str,
    metodos: &[String],
    config: &ConfigCcnHeuristico,
) -> HashMap<String, usize> {
    let limpo = remover_comentarios_e_strings(codigo, config);
    let palavras: HashSet<String> = if config.palavras_decisao.is_empty() {
        [
            "if", "elif", "elsif", "for", "while", "case", "when", "catch", "except", "and", "or",
        ]
        .into_iter()
        .map(String::from)
        .collect()
    } else {
        config.palavras_decisao.iter().cloned().collect()
    };

    let mut mapa = HashMap::new();
    for metodo in metodos {
        if let Some(corpo) = extrair_bloco_funcao(&limpo, metodo) {
            let ccn = 1 + contar_tokens_decisao(&corpo, &palavras);
            mapa.insert(metodo.clone(), ccn);
        }
    }
    mapa
}

pub fn remover_comentarios_e_strings(codigo: &str, config: &ConfigCcnHeuristico) -> String {
    let bytes = codigo.as_bytes();
    let len = bytes.len();
    let mut out = String::with_capacity(len);
    let mut i = 0;

    let linha_prefix = config.comentario_linha.as_bytes();
    let bloco_ini = config
        .comentario_bloco_inicio
        .as_deref()
        .map(str::as_bytes);
    let bloco_fim = config.comentario_bloco_fim.as_deref().map(str::as_bytes);

    while i < len {
        // Comentário de bloco
        if let (Some(ini), Some(fim)) = (bloco_ini, bloco_fim) {
            if !ini.is_empty() && bytes[i..].starts_with(ini) {
                i += ini.len();
                while i < len && !bytes[i..].starts_with(fim) {
                    if bytes[i] == b'\n' {
                        out.push('\n');
                    }
                    i += 1;
                }
                if i < len {
                    i += fim.len();
                }
                continue;
            }
        }

        // Comentário de linha
        if !linha_prefix.is_empty() && bytes[i..].starts_with(linha_prefix) {
            while i < len && bytes[i] != b'\n' {
                i += 1;
            }
            continue;
        }

        // Strings com aspas duplas ou simples
        if bytes[i] == b'"' || bytes[i] == b'\'' {
            let quote = bytes[i];
            out.push(' ');
            i += 1;
            while i < len {
                if bytes[i] == b'\\' && i + 1 < len {
                    i += 2;
                    continue;
                }
                if bytes[i] == quote {
                    i += 1;
                    break;
                }
                if bytes[i] == b'\n' {
                    out.push('\n');
                }
                i += 1;
            }
            continue;
        }

        out.push(bytes[i] as char);
        i += 1;
    }

    out
}

fn extrair_bloco_funcao(codigo: &str, nome: &str) -> Option<String> {
    let linhas: Vec<&str> = codigo.lines().collect();
    let inicio_idx = linhas.iter().position(|linha| eh_declaracao_funcao(linha, nome))?;

    // Verifica se a linguagem usa chaves `{ ... }` a partir da assinatura
    let resto = linhas[inicio_idx..].join("\n");
    if let Some(pos_abre) = resto.find('{') {
        // Garante que a chave pertence à assinatura (não é de outro bloco muito distante)
        let antes_chave = &resto[..pos_abre];
        if antes_chave.lines().count() <= 3 {
            let mut profundidade = 0usize;
            for (offset, ch) in resto[pos_abre..].char_indices() {
                if ch == '{' {
                    profundidade += 1;
                } else if ch == '}' {
                    profundidade -= 1;
                    if profundidade == 0 {
                        return Some(resto[pos_abre + 1..pos_abre + offset].to_string());
                    }
                }
            }
        }
    }

    // Fallback para linguagens sem chaves (Lua/Ruby/Elixir com `end` ou indentação)
    let indent_base = linhas[inicio_idx].len() - linhas[inicio_idx].trim_start().len();
    let mut corpo = Vec::new();
    for linha in linhas.iter().skip(inicio_idx + 1) {
        let trimmed = linha.trim();
        let indent = linha.len() - linha.trim_start().len();
        if trimmed == "end" && indent <= indent_base {
            break;
        }
        if !trimmed.is_empty() && indent <= indent_base && eh_inicio_outra_funcao(trimmed) {
            break;
        }
        corpo.push(*linha);
    }

    Some(corpo.join("\n"))
}

fn eh_declaracao_funcao(linha: &str, nome: &str) -> bool {
    let t = linha.trim();
    if !t.contains(nome) {
        return false;
    }
    let tokens: Vec<&str> = t
        .split(|c: char| !c.is_alphanumeric() && c != '_')
        .filter(|s| !s.is_empty())
        .collect();
    let tem_nome = tokens.contains(&nome);
    if !tem_nome {
        return false;
    }
    let tem_kw = tokens.iter().any(|tk| {
        matches!(
            *tk,
            "function" | "func" | "fn" | "def" | "defn" | "sub" | "proc"
        )
    });
    tem_kw || t.contains(&format!("{}(", nome))
}

fn eh_inicio_outra_funcao(trimmed: &str) -> bool {
    let primeiro = trimmed.split_whitespace().next().unwrap_or("");
    matches!(primeiro, "function" | "func" | "fn" | "def" | "sub" | "proc")
}

fn contar_tokens_decisao(corpo: &str, palavras: &HashSet<String>) -> usize {
    let mut total = 0usize;

    // Operadores simbólicos
    total += corpo.matches("&&").count();
    total += corpo.matches("||").count();
    total += corpo.matches("??").count();

    // Palavras-chave (tokenização exata por delimitadores não alfanuméricos)
    for token in corpo.split(|c: char| !c.is_alphanumeric() && c != '_') {
        if !token.is_empty() && palavras.contains(token) {
            total += 1;
        }
    }

    total
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn calcula_ccn_heuristico_para_awk() {
        let awk = r#"
function somar_pares(arr, n,   i, total) {
    # if comentario nao conta
    msg = "for while && ||"
    total = 0
    for (i = 1; i <= n; i++) {
        if (arr[i] > 0 && arr[i] % 2 == 0) {
            total += arr[i]
        }
    }
    return total
}
"#;
        let cfg = ConfigCcnHeuristico {
            comentario_linha: "#".into(),
            comentario_bloco_inicio: None,
            comentario_bloco_fim: None,
            palavras_decisao: vec!["if".into(), "for".into(), "while".into()],
        };
        let res = calcular_ccn_heuristico(awk, &["somar_pares".into()], &cfg);
        // 1 (base) + 1 (for) + 1 (if) + 1 (&&) = 4
        assert_eq!(res.get("somar_pares"), Some(&4));
    }

    #[test]
    fn calcula_ccn_heuristico_para_lua() {
        let lua = r#"
function contar_positivos(nums)
    local total = 0
    for _, n in ipairs(nums) do
        if n > 0 or n == 42 then
            total = total + 1
        end
    end
    return total
end
"#;
        let cfg = ConfigCcnHeuristico {
            comentario_linha: "--".into(),
            comentario_bloco_inicio: None,
            comentario_bloco_fim: None,
            palavras_decisao: vec!["if".into(), "elseif".into(), "for".into(), "while".into(), "and".into(), "or".into()],
        };
        let res = calcular_ccn_heuristico(lua, &["contar_positivos".into()], &cfg);
        assert_eq!(res.get("contar_positivos"), Some(&4));
    }
}
