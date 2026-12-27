use std::collections::BTreeMap;
use std::path::{Path, PathBuf};

use serde::{Deserialize, Serialize};

use crate::pack::carregar_pack;
use crate::protocol::ModoExercicio;
use crate::state::{carregar_estado, salvar_estado, sincronizar_progresso, EstadoTrilha};

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ResultadoInit {
    pub linguagem: String,
    pub tier: String,
    pub diretorio_trilha: String,
    pub arquivos_criados: Vec<String>,
    pub ja_existia: bool,
}

pub fn inicializar_trilha(root: &Path, lang_id: &str) -> Result<ResultadoInit, String> {
    let carregado = carregar_pack(root, lang_id)?;
    let trilha_dir = root.join("trilhas").join(&carregado.pack.id);
    let ja_existia = trilha_dir.is_dir();

    std::fs::create_dir_all(&trilha_dir)
        .map_err(|e| format!("erro ao criar {}: {}", trilha_dir.display(), e))?;

    let mut arquivos_criados = Vec::new();

    // Copiar template/ se existir (sem sobrescrever arquivos existentes do aluno)
    let template_dir = carregado.diretorio.join("template");
    if template_dir.is_dir() {
        copiar_diretorio_sem_sobrescrever(&template_dir, &trilha_dir, root, &mut arquivos_criados)?;
    }

    // Copiar sdk/ para trilhas/<lang>/sdk (ou caminho definido no template)
    let sdk_dir = carregado.diretorio.join("sdk");
    if sdk_dir.is_dir() {
        copiar_diretorio_sem_sobrescrever(&sdk_dir, &trilha_dir, root, &mut arquivos_criados)?;
    }

    // Garantir pastas padrão da trilha
    for sub in ["teoria", "exercicios", "testes", "vida_real"] {
        std::fs::create_dir_all(trilha_dir.join(sub))
            .map_err(|e| format!("erro ao criar subpasta {}: {}", sub, e))?;
    }

    if carregado.pack.id == "java" {
        std::fs::create_dir_all(trilha_dir.join("src").join("test").join("java"))
            .map_err(|e| format!("erro ao criar src/test/java: {}", e))?;
    }

    // Atualizar estado.json
    let mut estado = carregar_estado(root)?;
    estado.trilha_ativa = Some(carregado.pack.id.clone());
    estado
        .trilhas
        .entry(carregado.pack.id.clone())
        .or_insert_with(|| EstadoTrilha {
            linguagem: carregado.pack.id.clone(),
            tier: carregado.pack.tier.clone(),
            modulo_atual: "01_arrays_e_loops".to_string(),
            modo_atual: ModoExercicio::Fundamentos,
            exercicio_atual: None,
            modulos_concluidos: Vec::new(),
            competencias_dominadas: BTreeMap::new(),
            bosses_vencidos: BTreeMap::new(),
            vida_real_concluidos: BTreeMap::new(),
            historico: Vec::new(),
        });

    salvar_estado(root, &estado)?;
    sincronizar_progresso(root)?;

    Ok(ResultadoInit {
        linguagem: carregado.pack.id,
        tier: carregado.pack.tier,
        diretorio_trilha: format!("trilhas/{}", lang_id),
        arquivos_criados,
        ja_existia,
    })
}

fn copiar_diretorio_sem_sobrescrever(
    origem: &Path,
    destino: &Path,
    root: &Path,
    criados: &mut Vec<String>,
) -> Result<(), String> {
    std::fs::create_dir_all(destino)
        .map_err(|e| format!("erro ao criar {}: {}", destino.display(), e))?;

    let entries = std::fs::read_dir(origem)
        .map_err(|e| format!("erro ao ler {}: {}", origem.display(), e))?;

    for entry in entries {
        let entry = entry.map_err(|e| format!("erro de leitura de entrada: {}", e))?;
        let src_path: PathBuf = entry.path();
        let dst_path: PathBuf = destino.join(entry.file_name());

        if src_path.is_dir() {
            copiar_diretorio_sem_sobrescrever(&src_path, &dst_path, root, criados)?;
        } else if !dst_path.exists() {
            std::fs::copy(&src_path, &dst_path).map_err(|e| {
                format!(
                    "erro ao copiar {} para {}: {}",
                    src_path.display(),
                    dst_path.display(),
                    e
                )
            })?;
            let rel = dst_path
                .strip_prefix(root)
                .unwrap_or(&dst_path)
                .to_string_lossy()
                .replace('\\', "/");
            criados.push(rel);
        }
    }
    Ok(())
}
