use std::io::{self, IsTerminal, Write};
use std::path::Path;

use serde::{Deserialize, Serialize};

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum AgenteAlvo {
    Opencode,
    Claude,
    Cursor,
    Copilot,
    Padrao,
    Todos,
}

impl AgenteAlvo {
    pub fn parsear(valor: &str) -> Result<Self, String> {
        match valor.trim().to_ascii_lowercase().as_str() {
            "1" | "opencode" => Ok(Self::Opencode),
            "2" | "claude" | "claude-code" | "claudecode" => Ok(Self::Claude),
            "3" | "cursor" => Ok(Self::Cursor),
            "4" | "copilot" | "github-copilot" => Ok(Self::Copilot),
            "5" | "padrao" | "padrão" | "default" | "codex" | "antigravity" | "pi" | "ohmypi"
            | "gemini" | "universal" => Ok(Self::Padrao),
            "6" | "todos" | "all" => Ok(Self::Todos),
            outro => Err(format!(
                "agente desconhecido '{}'. Opções válidas: opencode, claude, cursor, copilot, padrao, todos",
                outro
            )),
        }
    }

    pub fn as_str(&self) -> &'static str {
        match self {
            Self::Opencode => "opencode",
            Self::Claude => "claude",
            Self::Cursor => "cursor",
            Self::Copilot => "copilot",
            Self::Padrao => "padrao",
            Self::Todos => "todos",
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ResultadoSetupAgent {
    pub agente: String,
    pub arquivos_criados: Vec<String>,
}

/// Pergunta interativamente qual agente o aluno usa quando está em um TTY real.
/// Fora de TTY (CI, pipes, testes), retorna `AgenteAlvo::Padrao` sem bloquear.
pub fn perguntar_agente_interativo() -> AgenteAlvo {
    if !io::stdin().is_terminal() || !io::stdout().is_terminal() {
        return AgenteAlvo::Padrao;
    }

    println!();
    println!("Qual agente de código você vai usar neste workspace?");
    println!("  [1] OpenCode      (cria opencode.json apontando para .beremiz/agentes/)");
    println!("  [2] Claude Code   (cria CLAUDE.md + .claude/agents/)");
    println!("  [3] Cursor        (cria .cursor/rules/beremiz.mdc)");
    println!("  [4] Copilot       (cria .github/copilot-instructions.md)");
    println!("  [5] Padrão global (Codex, Antigravity, Pi/OhMyPi, Gemini CLI — só AGENTS.md + .agents/skills/)");
    println!("  [6] Todos os adaptadores acima");
    print!("Escolha [1-6] (padrão 5): ");
    let _ = io::stdout().flush();

    let mut entrada = String::new();
    if io::stdin().read_line(&mut entrada).is_err() {
        return AgenteAlvo::Padrao;
    }

    let limpa = entrada.trim();
    if limpa.is_empty() {
        return AgenteAlvo::Padrao;
    }

    AgenteAlvo::parsear(limpa).unwrap_or_else(|_| {
        eprintln!("Opção inválida '{}', mantendo padrão global (.agents/skills + AGENTS.md).", limpa);
        AgenteAlvo::Padrao
    })
}

pub fn configurar_agente(root: &Path, alvo: AgenteAlvo) -> Result<ResultadoSetupAgent, String> {
    let mut criados = Vec::new();

    match alvo {
        AgenteAlvo::Opencode => escrever_opencode(root, &mut criados)?,
        AgenteAlvo::Claude => escrever_claude(root, &mut criados)?,
        AgenteAlvo::Cursor => escrever_cursor(root, &mut criados)?,
        AgenteAlvo::Copilot => escrever_copilot(root, &mut criados)?,
        AgenteAlvo::Padrao => {}
        AgenteAlvo::Todos => {
            escrever_opencode(root, &mut criados)?;
            escrever_claude(root, &mut criados)?;
            escrever_cursor(root, &mut criados)?;
            escrever_copilot(root, &mut criados)?;
        }
    }

    Ok(ResultadoSetupAgent {
        agente: alvo.as_str().to_string(),
        arquivos_criados: criados,
    })
}

fn escrever_arquivo(root: &Path, rel: &str, conteudo: &str, out: &mut Vec<String>) -> Result<(), String> {
    let full = root.join(rel);
    if let Some(parent) = full.parent() {
        std::fs::create_dir_all(parent)
            .map_err(|e| format!("erro ao criar {}: {}", parent.display(), e))?;
    }
    std::fs::write(&full, conteudo)
        .map_err(|e| format!("erro ao escrever {}: {}", full.display(), e))?;
    out.push(rel.to_string());
    Ok(())
}

fn escrever_opencode(root: &Path, out: &mut Vec<String>) -> Result<(), String> {
    let json = r##"{
  "$schema": "https://opencode.ai/config.json",
  "default_agent": "beremiz",
  "agents": {
    "beremiz": {
      "description": "Mentor principal Beremiz: onboarding, teoria, revisão, prova de mesa e ritmo da trilha",
      "mode": "primary",
      "color": "#e8c15c",
      "system": "{file:./.beremiz/agentes/beremiz.md}",
      "permissions": [
        { "action": "task", "resource": "*", "effect": "deny" },
        { "action": "task", "resource": "verificador", "effect": "allow" },
        { "action": "task", "resource": "revisor", "effect": "allow" },
        { "action": "task", "resource": "criador-exercicio", "effect": "allow" },
        { "action": "task", "resource": "guardiao-git", "effect": "allow" }
      ]
    },
    "verificador": {
      "description": "Validação técnica objetiva via beremiz-engine sem editar código",
      "mode": "subagent",
      "system": "{file:./.beremiz/agentes/verificador.md}",
      "permissions": [
        { "action": "edit", "resource": "*", "effect": "deny" },
        { "action": "task", "resource": "*", "effect": "deny" }
      ]
    },
    "revisor": {
      "description": "Revisão semântica, idiomática, clean code e complexidade sem editar código",
      "mode": "subagent",
      "system": "{file:./.beremiz/agentes/revisor.md}",
      "permissions": [
        { "action": "edit", "resource": "*", "effect": "deny" },
        { "action": "task", "resource": "*", "effect": "deny" }
      ]
    },
    "criador-exercicio": {
      "description": "Cria exatamente um próximo exercício permitido sem implementar a solução",
      "mode": "subagent",
      "system": "{file:./.beremiz/agentes/criador-exercicio.md}",
      "permissions": [
        { "action": "task", "resource": "*", "effect": "deny" }
      ]
    },
    "guardiao-git": {
      "description": "Valida branch e cria no máximo um commit explícito quando autorizado",
      "mode": "subagent",
      "system": "{file:./.beremiz/agentes/guardiao-git.md}",
      "permissions": [
        { "action": "edit", "resource": "*", "effect": "deny" },
        { "action": "task", "resource": "*", "effect": "deny" }
      ]
    }
  }
}
"##;
    escrever_arquivo(root, "opencode.json", json, out)
}

fn escrever_claude(root: &Path, out: &mut Vec<String>) -> Result<(), String> {
    let claude_md = r#"# CLAUDE.md — Beremiz

Leia e siga integralmente `AGENTS.md`, as regras em `.beremiz/regras/`, os papéis em `.beremiz/agentes/` e as skills em `.agents/skills/`.

Você atua como **Beremiz** (`.beremiz/agentes/beremiz.md`). Nunca implemente a função pendente do aluno.
"#;
    escrever_arquivo(root, "CLAUDE.md", claude_md, out)?;

    let subagentes = [
        (
            "verificador",
            "Validação técnica objetiva via beremiz-engine sem editar código",
            "Read, Bash, Glob, Grep",
            ".beremiz/agentes/verificador.md",
        ),
        (
            "revisor",
            "Revisão semântica, idiomática, clean code e complexidade sem editar código",
            "Read, Glob, Grep",
            ".beremiz/agentes/revisor.md",
        ),
        (
            "criador-exercicio",
            "Cria exatamente um próximo exercício permitido sem implementar a solução",
            "Read, Write, Edit, Bash, Glob, Grep",
            ".beremiz/agentes/criador-exercicio.md",
        ),
        (
            "guardiao-git",
            "Valida branch e cria no máximo um commit explícito quando autorizado",
            "Read, Bash",
            ".beremiz/agentes/guardiao-git.md",
        ),
    ];

    for (nome, desc, tools, fonte) in subagentes {
        let conteudo = format!(
            "---\nname: {}\ndescription: {}\ntools: {}\n---\n\nLeia e siga estritamente `{}` e `AGENTS.md`.\n",
            nome, desc, tools, fonte
        );
        escrever_arquivo(root, &format!(".claude/agents/{}.md", nome), &conteudo, out)?;
    }
    Ok(())
}

fn escrever_cursor(root: &Path, out: &mut Vec<String>) -> Result<(), String> {
    let mdc = r#"---
description: Manual principal do Beremiz (mentoria progressiva de algoritmos e estruturas de dados)
alwaysApply: true
---

Leia e siga integralmente `AGENTS.md`, as regras em `.beremiz/regras/`, os papéis em `.beremiz/agentes/` e as skills em `.agents/skills/`.

Você atua como **Beremiz** (`.beremiz/agentes/beremiz.md`). Nunca implemente a função pendente do aluno.
"#;
    escrever_arquivo(root, ".cursor/rules/beremiz.mdc", mdc, out)
}

fn escrever_copilot(root: &Path, out: &mut Vec<String>) -> Result<(), String> {
    let copilot_md = r#"# Instruções do Beremiz para GitHub Copilot

Leia e siga integralmente `AGENTS.md`, as regras em `.beremiz/regras/`, os papéis em `.beremiz/agentes/` e as skills em `.agents/skills/`.

Você atua como **Beremiz** (`.beremiz/agentes/beremiz.md`). Nunca implemente a função pendente do aluno.
"#;
    escrever_arquivo(root, ".github/copilot-instructions.md", copilot_md, out)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn parseia_todos_aliases_de_agentes() {
        assert_eq!(AgenteAlvo::parsear("opencode").unwrap(), AgenteAlvo::Opencode);
        assert_eq!(AgenteAlvo::parsear("claude-code").unwrap(), AgenteAlvo::Claude);
        assert_eq!(AgenteAlvo::parsear("cursor").unwrap(), AgenteAlvo::Cursor);
        assert_eq!(AgenteAlvo::parsear("copilot").unwrap(), AgenteAlvo::Copilot);
        assert_eq!(AgenteAlvo::parsear("codex").unwrap(), AgenteAlvo::Padrao);
        assert_eq!(AgenteAlvo::parsear("antigravity").unwrap(), AgenteAlvo::Padrao);
        assert_eq!(AgenteAlvo::parsear("ohmypi").unwrap(), AgenteAlvo::Padrao);
        assert_eq!(AgenteAlvo::parsear("todos").unwrap(), AgenteAlvo::Todos);
    }

    #[test]
    fn gera_opencode_json_valido() {
        let tmp = tempfile::tempdir().unwrap();
        let res = configurar_agente(tmp.path(), AgenteAlvo::Opencode).unwrap();
        assert_eq!(res.arquivos_criados, vec!["opencode.json"]);
        let raw = std::fs::read_to_string(tmp.path().join("opencode.json")).unwrap();
        let parsed: serde_json::Value = serde_json::from_str(&raw).unwrap();
        assert_eq!(parsed["default_agent"], "beremiz");
        assert_eq!(parsed["agents"]["beremiz"]["mode"], "primary");
        assert_eq!(parsed["agents"]["revisor"]["mode"], "subagent");
    }

    #[test]
    fn gera_todos_adaptadores() {
        let tmp = tempfile::tempdir().unwrap();
        let res = configurar_agente(tmp.path(), AgenteAlvo::Todos).unwrap();
        assert!(tmp.path().join("opencode.json").is_file());
        assert!(tmp.path().join("CLAUDE.md").is_file());
        assert!(tmp.path().join(".claude/agents/revisor.md").is_file());
        assert!(tmp.path().join(".cursor/rules/beremiz.mdc").is_file());
        assert!(tmp.path().join(".github/copilot-instructions.md").is_file());
        assert_eq!(res.arquivos_criados.len(), 8);
    }
}
