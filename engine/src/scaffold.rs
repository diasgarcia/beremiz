use std::cmp::Ordering;
use std::path::Path;

use serde::{Deserialize, Serialize};

include!(concat!(env!("OUT_DIR"), "/scaffold_assets.rs"));

pub const VERSAO_MOTOR: &str = env!("CARGO_PKG_VERSION");

const ARMADILHAS_INICIAL: &str = r#"{
  "versao_schema": 1,
  "armadilhas": []
}
"#;

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ResultadoNew {
    pub destino: String,
    pub arquivos_criados: usize,
    pub agente: String,
    pub arquivos_agente: Vec<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ResultadoUpdate {
    pub destino: String,
    pub dry_run: bool,
    pub versao_anterior: Option<String>,
    pub versao_atual: String,
    pub criados: Vec<String>,
    pub atualizados: Vec<String>,
    pub inalterados: usize,
}

/// Atualiza os arquivos de plataforma de um workspace Beremiz existente (`AGENTS.md`,
/// `.agents/skills/`, `.beremiz/{agentes,regras,curriculo,linguagens}/` e `scripts/`)
/// preservando intactos `trilhas/` (exceto SDKs oficiais), `.beremiz/estado.json`,
/// `.beremiz/armadilhas.json`, `.beremiz/linguagens-locais/`, `PROGRESSO.md`,
/// `README.md`, `.gitignore` e arquivos de adaptadores de agente.
///
/// Bloqueia downgrade silencioso caso o CLI seja mais antigo que `versao_plataforma`
/// registrada em `.beremiz/estado.json` (salvo quando `force == true`).
pub fn atualizar_workspace(
    root: &Path,
    dry_run: bool,
    force: bool,
) -> Result<ResultadoUpdate, String> {
    if !root.join(".beremiz").is_dir() {
        return Err(format!(
            "diretório '{}' não parece ser um workspace Beremiz (.beremiz/ não encontrado)",
            root.display()
        ));
    }

    let mut estado_opt = crate::state::carregar_estado(root).ok();
    let versao_anterior = estado_opt
        .as_ref()
        .and_then(|e| e.versao_plataforma.clone());

    if !force {
        if let Some(ref ws_ver) = versao_anterior {
            if comparar_semver(VERSAO_MOTOR, ws_ver) == Some(Ordering::Less) {
                return Err(format!(
                    "downgrade bloqueado: seu beremiz CLI está na versão {} mas este workspace já está na {}.\nAtualize o CLI primeiro com: npm install -g @diasgarcia/beremiz@latest (ou passe --force para sobrescrever mesmo assim).",
                    VERSAO_MOTOR, ws_ver
                ));
            }
        }
    }

    let mut criados = Vec::new();
    let mut atualizados = Vec::new();
    let mut inalterados = 0usize;

    for (rel, bytes) in SCAFFOLD_FILES {
        // Nunca sobrescreve arquivos que pertencem ao estado/personalização do aluno
        if matches!(*rel, "PROGRESSO.md" | ".gitignore" | "README.md") {
            continue;
        }

        let full = root.join(rel);
        if full.is_file() {
            let atual = std::fs::read(&full)
                .map_err(|e| format!("erro ao ler {}: {}", full.display(), e))?;
            if conteudo_equivalente(&atual, bytes) {
                inalterados += 1;
                continue;
            }
            if !dry_run {
                std::fs::write(&full, bytes)
                    .map_err(|e| format!("erro ao atualizar {}: {}", full.display(), e))?;
                #[cfg(unix)]
                if rel.ends_with(".sh") {
                    use std::os::unix::fs::PermissionsExt;
                    let _ = std::fs::set_permissions(&full, std::fs::Permissions::from_mode(0o755));
                }
            }
            atualizados.push((*rel).to_string());
        } else {
            if !dry_run {
                if let Some(parent) = full.parent() {
                    std::fs::create_dir_all(parent)
                        .map_err(|e| format!("erro ao criar {}: {}", parent.display(), e))?;
                }
                std::fs::write(&full, bytes)
                    .map_err(|e| format!("erro ao escrever {}: {}", full.display(), e))?;
                #[cfg(unix)]
                if rel.ends_with(".sh") {
                    use std::os::unix::fs::PermissionsExt;
                    let _ = std::fs::set_permissions(&full, std::fs::Permissions::from_mode(0o755));
                }
            }
            criados.push((*rel).to_string());
        }
    }

    // Sincroniza SDKs de trilhas oficiais já inicializadas (preservando exercícios,
    // testes, vida_real, teoria e templates do aluno) e garante a pasta testes/.
    let trilhas_root = root.join("trilhas");
    if trilhas_root.is_dir() {
        for lang in ["python", "cpp", "java", "typescript", "javascript"] {
            let trilha_dir = trilhas_root.join(lang);
            if !trilha_dir.is_dir() {
                continue;
            }
            if !dry_run {
                let _ = std::fs::create_dir_all(trilha_dir.join("testes"));
                if lang == "java" {
                    let _ = std::fs::create_dir_all(trilha_dir.join("src").join("test").join("java"));
                }
            }
            let sdk_prefix = format!(".beremiz/linguagens/{}/sdk/", lang);
            for (rel, bytes) in SCAFFOLD_FILES {
                if let Some(sub) = rel.strip_prefix(&sdk_prefix) {
                    let dst = trilha_dir.join(sub);
                    let dst_rel = format!("trilhas/{}/{}", lang, sub);
                    if dst.is_file() {
                        let atual = std::fs::read(&dst)
                            .map_err(|e| format!("erro ao ler {}: {}", dst.display(), e))?;
                        if conteudo_equivalente(&atual, bytes) {
                            inalterados += 1;
                            continue;
                        }
                        if !dry_run {
                            std::fs::write(&dst, bytes)
                                .map_err(|e| format!("erro ao atualizar {}: {}", dst.display(), e))?;
                        }
                        atualizados.push(dst_rel);
                    } else {
                        if !dry_run {
                            if let Some(parent) = dst.parent() {
                                std::fs::create_dir_all(parent)
                                    .map_err(|e| format!("erro ao criar {}: {}", parent.display(), e))?;
                            }
                            std::fs::write(&dst, bytes)
                                .map_err(|e| format!("erro ao escrever {}: {}", dst.display(), e))?;
                        }
                        criados.push(dst_rel);
                    }
                }
            }
        }
    }

    if !dry_run {
        if let Some(ref mut est) = estado_opt {
            if est.versao_plataforma.as_deref() != Some(VERSAO_MOTOR) {
                est.versao_plataforma = Some(VERSAO_MOTOR.to_string());
                let _ = crate::state::salvar_estado(root, est);
            }
        }
        let _ = crate::state::sincronizar_progresso(root);
    }

    Ok(ResultadoUpdate {
        destino: root.to_string_lossy().into_owned(),
        dry_run,
        versao_anterior,
        versao_atual: VERSAO_MOTOR.to_string(),
        criados,
        atualizados,
        inalterados,
    })
}

/// Compara versões SemVer simples (`major.minor.patch`, ignorando prefixo `v` e sufixo `-pre`).
pub fn comparar_semver(a: &str, b: &str) -> Option<Ordering> {
    let parse = |s: &str| -> Option<(u64, u64, u64)> {
        let limpa = s.trim().trim_start_matches('v').split('-').next()?;
        let mut partes = limpa.split('.');
        let major = partes.next()?.parse().ok()?;
        let minor = partes.next()?.parse().ok()?;
        let patch = partes.next().unwrap_or("0").parse().ok()?;
        Some((major, minor, patch))
    };
    Some(parse(a)?.cmp(&parse(b)?))
}

/// Compara dois arquivos ignorando diferenças exclusivas de fim de linha (`CRLF` vs `LF`),
/// evitando reescritas e diffs falsos no Windows com `core.autocrlf=true`.
fn conteudo_equivalente(atual: &[u8], esperado: &[u8]) -> bool {
    if atual == esperado {
        return true;
    }
    match (std::str::from_utf8(atual), std::str::from_utf8(esperado)) {
        (Ok(a), Ok(b)) => a.replace("\r\n", "\n") == b.replace("\r\n", "\n"),
        _ => false,
    }
}

/// Materializa um workspace limpo de estudos do Beremiz (sem o código-fonte `engine/`),
/// contendo AGENTS.md, .agents/skills/, .beremiz/ (agentes, regras, currículo, packs e estado limpo),
/// scripts/ e PROGRESSO.md.
pub fn criar_workspace(
    destino: &Path,
    sobrescrever: bool,
    agente: crate::agents::AgenteAlvo,
) -> Result<ResultadoNew, String> {
    if destino.exists() && !sobrescrever {
        let mut entries = std::fs::read_dir(destino)
            .map_err(|e| format!("erro ao inspecionar {}: {}", destino.display(), e))?;
        if entries.next().is_some() {
            return Err(format!(
                "diretório '{}' não está vazio (use --force para sobrescrever arquivos do template)",
                destino.display()
            ));
        }
    }

    std::fs::create_dir_all(destino)
        .map_err(|e| format!("erro ao criar diretório {}: {}", destino.display(), e))?;

    let mut criados = 0usize;

    for (rel, bytes) in SCAFFOLD_FILES {
        let full = destino.join(rel);
        if let Some(parent) = full.parent() {
            std::fs::create_dir_all(parent)
                .map_err(|e| format!("erro ao criar {}: {}", parent.display(), e))?;
        }
        std::fs::write(&full, bytes)
            .map_err(|e| format!("erro ao escrever {}: {}", full.display(), e))?;

        #[cfg(unix)]
        if rel.ends_with(".sh") {
            use std::os::unix::fs::PermissionsExt;
            let _ = std::fs::set_permissions(&full, std::fs::Permissions::from_mode(0o755));
        }

        criados += 1;
    }

    // Sempre gera estado.json (com versao_plataforma) e armadilhas.json zerados para um novo aluno
    let beremiz_dir = destino.join(".beremiz");
    std::fs::create_dir_all(&beremiz_dir)
        .map_err(|e| format!("erro ao criar .beremiz/: {}", e))?;
    let estado_inicial = format!(
        "{{\n  \"versao_schema\": 1,\n  \"versao_plataforma\": \"{}\",\n  \"trilha_ativa\": null,\n  \"trilhas\": {{}}\n}}\n",
        VERSAO_MOTOR
    );
    std::fs::write(beremiz_dir.join("estado.json"), estado_inicial)
        .map_err(|e| format!("erro ao escrever estado.json: {}", e))?;
    std::fs::write(beremiz_dir.join("armadilhas.json"), ARMADILHAS_INICIAL)
        .map_err(|e| format!("erro ao escrever armadilhas.json: {}", e))?;
    criados += 2;

    let setup_ag = crate::agents::configurar_agente(destino, agente)?;
    criados += setup_ag.arquivos_criados.len();

    Ok(ResultadoNew {
        destino: destino.to_string_lossy().into_owned(),
        arquivos_criados: criados,
        agente: setup_ag.agente,
        arquivos_agente: setup_ag.arquivos_criados,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn compara_versoes_semver_corretamente() {
        assert_eq!(comparar_semver("0.4.0", "0.4.1"), Some(Ordering::Less));
        assert_eq!(comparar_semver("0.4.2", "0.4.2"), Some(Ordering::Equal));
        assert_eq!(comparar_semver("0.5.0", "0.4.9"), Some(Ordering::Greater));
        assert_eq!(comparar_semver("v1.0.0", "0.9.9"), Some(Ordering::Greater));
        assert_eq!(comparar_semver("invalida", "0.4.1"), None);
    }
}
