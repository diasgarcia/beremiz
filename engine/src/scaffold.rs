use std::path::Path;

use serde::{Deserialize, Serialize};

include!(concat!(env!("OUT_DIR"), "/scaffold_assets.rs"));

const ESTADO_INICIAL: &str = r#"{
  "versao_schema": 1,
  "trilha_ativa": null,
  "trilhas": {}
}
"#;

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

    // Sempre gera estado.json e armadilhas.json zerados para um novo aluno
    let beremiz_dir = destino.join(".beremiz");
    std::fs::create_dir_all(&beremiz_dir)
        .map_err(|e| format!("erro ao criar .beremiz/: {}", e))?;
    std::fs::write(beremiz_dir.join("estado.json"), ESTADO_INICIAL)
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
