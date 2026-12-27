use std::env;
use std::fs;
use std::path::{Path, PathBuf};

fn main() {
    let manifest_dir = PathBuf::from(env::var("CARGO_MANIFEST_DIR").unwrap());
    let repo_root = manifest_dir
        .parent()
        .expect("engine deve estar dentro da raiz do repositório beremiz");

    let out_dir = PathBuf::from(env::var("OUT_DIR").unwrap());
    let out_file = out_dir.join("scaffold_assets.rs");

    let mut arquivos: Vec<(String, PathBuf)> = Vec::new();

    // Arquivos individuais da raiz incluídos no scaffold limpo (sem engine/ nem .git/)
    for nome in ["AGENTS.md", "README.md", "PROGRESSO.md", ".gitignore"] {
        let p = repo_root.join(nome);
        if p.is_file() {
            println!("cargo:rerun-if-changed={}", p.display());
            arquivos.push((nome.to_string(), p));
        }
    }

    // Diretórios incluídos recursivamente
    for rel_dir in [
        ".agents/skills",
        ".beremiz/agentes",
        ".beremiz/regras",
        ".beremiz/curriculo",
        ".beremiz/linguagens",
        "scripts",
    ] {
        let dir = repo_root.join(rel_dir);
        if dir.is_dir() {
            coletar_dir(&dir, repo_root, &mut arquivos);
        }
    }

    arquivos.sort_by(|a, b| a.0.cmp(&b.0));

    let mut codigo = String::from("pub const SCAFFOLD_FILES: &[(&str, &[u8])] = &[\n");
    for (rel, abs) in &arquivos {
        let abs_norm = abs.to_string_lossy().replace('\\', "/");
        codigo.push_str(&format!(
            "    ({:?}, include_bytes!({:?})),\n",
            rel, abs_norm
        ));
    }
    codigo.push_str("];\n");

    fs::write(&out_file, codigo).expect("falha ao gerar scaffold_assets.rs");
}

fn coletar_dir(dir: &Path, root: &Path, out: &mut Vec<(String, PathBuf)>) {
    println!("cargo:rerun-if-changed={}", dir.display());
    let Ok(entries) = fs::read_dir(dir) else {
        return;
    };
    let mut paths: Vec<PathBuf> = entries.flatten().map(|e| e.path()).collect();
    paths.sort();

    for path in paths {
        let Some(name) = path.file_name().and_then(|n| n.to_str()) else {
            continue;
        };
        if matches!(name, "target" | "node_modules" | "__pycache__" | "bin" | ".git") {
            continue;
        }
        if path.is_dir() {
            coletar_dir(&path, root, out);
        } else if path.is_file() {
            println!("cargo:rerun-if-changed={}", path.display());
            let rel = path
                .strip_prefix(root)
                .unwrap()
                .to_string_lossy()
                .replace('\\', "/");
            out.push((rel, path));
        }
    }
}
