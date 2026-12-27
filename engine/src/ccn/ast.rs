use std::collections::HashMap;

use tree_sitter::{Language, Node, Parser};

pub fn resolver_linguagem(gramatica: &str) -> Option<Language> {
    match gramatica.to_ascii_lowercase().as_str() {
        "python" | "py" => Some(tree_sitter_python::LANGUAGE.into()),
        "cpp" | "c++" | "cxx" => Some(tree_sitter_cpp::LANGUAGE.into()),
        "java" => Some(tree_sitter_java::LANGUAGE.into()),
        "typescript" | "ts" => Some(tree_sitter_typescript::LANGUAGE_TYPESCRIPT.into()),
        "tsx" => Some(tree_sitter_typescript::LANGUAGE_TSX.into()),
        "javascript" | "js" | "mjs" => Some(tree_sitter_javascript::LANGUAGE.into()),
        "go" | "golang" => Some(tree_sitter_go::LANGUAGE.into()),
        "rust" | "rs" => Some(tree_sitter_rust::LANGUAGE.into()),
        "c" => Some(tree_sitter_c::LANGUAGE.into()),
        "csharp" | "c#" | "cs" => Some(tree_sitter_c_sharp::LANGUAGE.into()),
        "ruby" | "rb" => Some(tree_sitter_ruby::LANGUAGE.into()),
        _ => None,
    }
}

pub fn gramatica_suportada(gramatica: &str) -> bool {
    resolver_linguagem(gramatica).is_some()
}

pub fn parsear_arvore(codigo: &str, gramatica: &str) -> Result<tree_sitter::Tree, String> {
    let lang = resolver_linguagem(gramatica)
        .ok_or_else(|| format!("gramática '{}' não suportada em tree-sitter", gramatica))?;
    let mut parser = Parser::new();
    parser
        .set_language(&lang)
        .map_err(|e| format!("falha ao configurar parser '{}': {}", gramatica, e))?;
    parser
        .parse(codigo, None)
        .ok_or_else(|| "falha ao parsear código fonte".to_string())
}

pub fn calcular_ccn_ast(codigo: &str, gramatica: &str) -> Result<HashMap<String, usize>, String> {
    let tree = parsear_arvore(codigo, gramatica)?;
    let mut resultados = HashMap::new();
    coletar_funcoes(tree.root_node(), codigo.as_bytes(), &mut resultados);
    Ok(resultados)
}

fn coletar_funcoes(node: Node<'_>, src: &[u8], out: &mut HashMap<String, usize>) {
    if let Some((nome, corpo)) = extrair_funcao(node, src) {
        let ccn = 1 + peso_decisao_no(corpo, src) + contar_decisoes(corpo, src);
        out.entry(nome)
            .and_modify(|atual| {
                if ccn > *atual {
                    *atual = ccn;
                }
            })
            .or_insert(ccn);
    }

    let mut cursor = node.walk();
    for child in node.children(&mut cursor) {
        coletar_funcoes(child, src, out);
    }
}

fn extrair_funcao<'a>(node: Node<'a>, src: &[u8]) -> Option<(String, Node<'a>)> {
    let kind = node.kind();
    match kind {
        // Python, Java, TS/JS, Go, Rust, C#, Ruby
        "function_definition"
        | "function_declaration"
        | "method_declaration"
        | "method_definition"
        | "function_item"
        | "method"
        | "singleton_method" => {
            let nome = extrair_nome_funcao(node, src)?;
            let corpo = node.child_by_field_name("body").unwrap_or(node);
            Some((nome, corpo))
        }
        // JS/TS: const somar = (...) => { ... } ou const somar = function(...) { ... }
        "variable_declarator" => {
            let valor = node.child_by_field_name("value")?;
            if matches!(
                valor.kind(),
                "arrow_function" | "function_expression" | "function"
            ) {
                let nome = texto_no(node.child_by_field_name("name")?, src)?;
                let corpo = valor.child_by_field_name("body").unwrap_or(valor);
                Some((nome, corpo))
            } else {
                None
            }
        }
        _ => None,
    }
}

fn extrair_nome_funcao(node: Node<'_>, src: &[u8]) -> Option<String> {
    if let Some(name_node) = node.child_by_field_name("name") {
        if let Some(txt) = texto_no(name_node, src) {
            return Some(limpar_identificador(&txt));
        }
    }

    // C / C++: function_definition -> declarator: function_declarator -> declarator: identifier / field_identifier / qualified_identifier
    if let Some(decl) = node.child_by_field_name("declarator") {
        if let Some(nome) = extrair_identificador_declarator(decl, src) {
            return Some(nome);
        }
    }

    None
}

fn extrair_identificador_declarator(node: Node<'_>, src: &[u8]) -> Option<String> {
    match node.kind() {
        "identifier" | "field_identifier" | "destructor_name" => texto_no(node, src),
        "qualified_identifier" => {
            if let Some(n) = node.child_by_field_name("name") {
                extrair_identificador_declarator(n, src)
            } else {
                texto_no(node, src).map(|s| limpar_identificador(&s))
            }
        }
        _ => {
            if let Some(inner) = node.child_by_field_name("declarator") {
                if let Some(nome) = extrair_identificador_declarator(inner, src) {
                    return Some(nome);
                }
            }
            let mut cursor = node.walk();
            for child in node.children(&mut cursor) {
                if let Some(nome) = extrair_identificador_declarator(child, src) {
                    return Some(nome);
                }
            }
            None
        }
    }
}

fn limpar_identificador(s: &str) -> String {
    s.rsplit("::")
        .next()
        .unwrap_or(s)
        .trim()
        .to_string()
}

fn texto_no(node: Node<'_>, src: &[u8]) -> Option<String> {
    node.utf8_text(src).ok().map(|s| s.trim().to_string())
}

fn eh_funcao_aninhada(kind: &str) -> bool {
    matches!(
        kind,
        "function_definition"
            | "function_declaration"
            | "function_expression"
            | "arrow_function"
            | "lambda"
            | "lambda_expression"
            | "closure_expression"
            | "function_item"
            | "method_declaration"
            | "method_definition"
            | "func_literal"
    )
}

fn contar_decisoes(node: Node<'_>, src: &[u8]) -> usize {
    let mut total = 0usize;
    let mut cursor = node.walk();

    for child in node.children(&mut cursor) {
        let kind = child.kind();

        // Não somar decisões pertencentes a funções aninhadas no CCN da função externa.
        if eh_funcao_aninhada(kind) {
            continue;
        }

        total += peso_decisao_no(child, src);
        total += contar_decisoes(child, src);
    }

    total
}

fn peso_decisao_no(node: Node<'_>, src: &[u8]) -> usize {
    // Tokens anônimos (palavras-chave literais como "if", "for", "while") não devem contar
    // em duplicidade com os nós nomeados (ex: `if_statement`, `for_statement`).
    if !node.is_named() {
        return 0;
    }

    match node.kind() {
        // Condicionais
        "if_statement"
        | "if_expression"
        | "elif_clause"
        | "elsif"
        | "conditional_expression"
        | "ternary_expression"
        | "if"
        | "unless"
        | "if_modifier"
        | "unless_modifier" => 1,

        // Laços
        "for_statement"
        | "for_in_statement"
        | "for_range_loop"
        | "for_expression"
        | "enhanced_for_statement"
        | "foreach_statement"
        | "while_statement"
        | "while_expression"
        | "do_statement"
        | "loop_expression"
        | "for"
        | "while"
        | "until"
        | "list_comprehension"
        | "set_comprehension"
        | "dictionary_comprehension"
        | "generator_expression" => 1,

        // Switch / Match cases (ignorando default)
        "switch_case" | "case_clause" | "expression_case" | "communication_case" | "match_arm"
        | "when" => 1,
        "case_statement" => {
            // Em C/C++/Java, distinguir `case` de `default`
            let texto = texto_no(node, src).unwrap_or_default();
            if texto.starts_with("default") { 0 } else { 1 }
        }
        "switch_block_statement_group" => {
            let mut tem_case = false;
            let mut c = node.walk();
            for ch in node.children(&mut c) {
                if ch.kind() == "switch_label" {
                    let t = texto_no(ch, src).unwrap_or_default();
                    if t.starts_with("case") {
                        tem_case = true;
                    }
                }
            }
            usize::from(tem_case)
        }

        // Tratamento de exceções
        "catch_clause" | "except_clause" | "rescue" => 1,

        // Operadores lógicos de curto-circuito (Python `boolean_operator` usa and/or)
        "boolean_operator" => 1,
        "binary_expression" | "logical_expression" | "binary" => {
            if let Some(op) = node.child_by_field_name("operator") {
                let op_txt = texto_no(op, src).unwrap_or_default();
                if matches!(op_txt.as_str(), "&&" | "||" | "??" | "and" | "or") {
                    1
                } else {
                    0
                }
            } else {
                0
            }
        }

        // Cláusula `if` dentro de list comprehension em Python
        "if_clause" => 1,

        _ => 0,
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn calcula_ccn_python() {
        let codigo = r#"
def somar_pares(numeros: list[int]) -> int:
    # if dentro de comentario nao conta
    texto = "for while && ||"
    total = 0
    for n in numeros:
        if n > 0 and n % 2 == 0:
            total += n
    return total
"#;
        let mapa = calcular_ccn_ast(codigo, "python").unwrap();
        // 1 (base) + 1 (for) + 1 (if) + 1 (and) = 4
        assert_eq!(mapa.get("somar_pares"), Some(&4));
    }

    #[test]
    fn calcula_ccn_typescript_e_arrow() {
        let codigo = r#"
export function buscar(nums: readonly number[], alvo: number): number {
  for (let i = 0; i < nums.length; i += 1) {
    if (nums[i] === alvo) return i;
  }
  return -1;
}

export const ehPar = (n: number): boolean => n % 2 === 0 || n === 0;
"#;
        let mapa = calcular_ccn_ast(codigo, "typescript").unwrap();
        assert_eq!(mapa.get("buscar"), Some(&3));
        assert_eq!(mapa.get("ehPar"), Some(&2));
    }

    #[test]
    fn calcula_ccn_java() {
        let codigo = r#"
public class Exercicio01 {
    public static int contar(int[] nums) {
        int c = 0;
        for (int n : nums) {
            if (n > 0) {
                c++;
            }
        }
        return c;
    }
}
"#;
        let mapa = calcular_ccn_ast(codigo, "java").unwrap();
        assert_eq!(mapa.get("contar"), Some(&3));
    }

    #[test]
    fn calcula_ccn_cpp() {
        let codigo = r#"
#include <vector>
int somar(const std::vector<int>& nums) {
    int total = 0;
    for (int n : nums) {
        if (n > 0 || n < -10) {
            total += n;
        }
    }
    return total;
}
"#;
        let mapa = calcular_ccn_ast(codigo, "cpp").unwrap();
        assert_eq!(mapa.get("somar"), Some(&4));
    }

    #[test]
    fn calcula_ccn_go_e_rust() {
        let go_code = r#"
package main
func somar(nums []int) int {
    total := 0
    for _, n := range nums {
        total += n
    }
    return total
}
"#;
        assert_eq!(calcular_ccn_ast(go_code, "go").unwrap().get("somar"), Some(&2));

        let rust_code = r#"
fn somar(nums: &[i32]) -> i32 {
    let mut total = 0;
    for &n in nums {
        if n > 0 { total += n; }
    }
    total
}
"#;
        assert_eq!(calcular_ccn_ast(rust_code, "rust").unwrap().get("somar"), Some(&3));
    }

    #[test]
    fn calcula_ccn_ruby_csharp_e_c() {
        let ruby = r#"
def contar(nums)
  c = 0
  for n in nums
    if n > 0
      c += 1
    end
  end
  c
end
"#;
        assert_eq!(calcular_ccn_ast(ruby, "ruby").unwrap().get("contar"), Some(&3));

        let csharp = r#"
class Ex {
    public static int Contar(int[] nums) {
        int c = 0;
        foreach (var n in nums) {
            if (n > 0 && n < 10) c++;
        }
        return c;
    }
}
"#;
        assert_eq!(calcular_ccn_ast(csharp, "csharp").unwrap().get("Contar"), Some(&4));

        let c_code = r#"
int buscar(int* arr, int n, int alvo) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == alvo) return i;
    }
    return -1;
}
"#;
        assert_eq!(calcular_ccn_ast(c_code, "c").unwrap().get("buscar"), Some(&3));
    }
}
