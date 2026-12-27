use std::path::{Path, PathBuf};

use beremiz_engine::ccn::ModoCcn;
use beremiz_engine::init;
use beremiz_engine::pack;
use beremiz_engine::protocol::ModoExercicio;
use beremiz_engine::runner::{self, OpcoesRun};
use beremiz_engine::state;

fn repo_root() -> PathBuf {
    Path::new(env!("CARGO_MANIFEST_DIR"))
        .parent()
        .expect("engine deve estar dentro da raiz do beremiz")
        .to_path_buf()
}

fn preparar_workspace_temporario() -> tempfile::TempDir {
    let tmp = tempfile::tempdir().unwrap();
    let src_beremiz = repo_root().join(".beremiz");
    let dst_beremiz = tmp.path().join(".beremiz");
    copiar_recursivo(&src_beremiz, &dst_beremiz);
    tmp
}

fn copiar_recursivo(src: &Path, dst: &Path) {
    std::fs::create_dir_all(dst).unwrap();
    for entry in std::fs::read_dir(src).unwrap() {
        let entry = entry.unwrap();
        let name = entry.file_name();
        if name == "bin" {
            continue;
        }
        let s = entry.path();
        let d = dst.join(name);
        if s.is_dir() {
            copiar_recursivo(&s, &d);
        } else {
            std::fs::copy(&s, &d).unwrap();
        }
    }
}

#[test]
fn todos_os_11_modulos_e_5_packs_tier1_carregam_sem_erro() {
    let root = repo_root();
    let roadmap = state::carregar_roadmap(&root).unwrap();
    assert_eq!(roadmap.modulos.len(), 11);

    for m in &roadmap.modulos {
        let modulo = state::carregar_modulo(&root, &m.id).unwrap();
        assert!(!modulo.competencias.is_empty(), "módulo {} sem competências", m.id);
        assert!(!modulo.bosses_leetcode.is_empty(), "módulo {} sem bosses", m.id);
    }

    for lang in ["python", "cpp", "java", "typescript", "javascript"] {
        let p = pack::carregar_pack(&root, lang).unwrap();
        assert_eq!(p.pack.tier, "oficial");
    }
}

#[test]
fn ponta_a_ponta_python_fundamentos_e_vida_real() {
    let tmp = preparar_workspace_temporario();
    let root = tmp.path();

    let p = pack::carregar_pack(root, "python").unwrap();
    if !pack::executar_doctor(&p.pack).disponivel {
        return;
    }

    init::inicializar_trilha(root, "python").unwrap();
    assert!(root.join("PROGRESSO.md").is_file());

    // 1. Modo fundamentos: loop manual limpo + escala
    let ex = root.join("trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py");
    std::fs::create_dir_all(ex.parent().unwrap()).unwrap();
    std::fs::write(
        &ex,
        r#"from beremiz_sdk import iniciar, resultado, escala, finalizar

def somar(numeros: list[int]) -> int:
    total = 0
    for n in numeros:
        total += n
    return total

iniciar(arquivo_fonte=__file__, limite_ccn=3, metodos=["somar"], modo="fundamentos")
resultado("comum", 15, somar([1, 2, 3, 4, 5]))
resultado("vazio", 0, somar([]))
resultado("negativos", -9, somar([-2, -3, -4]))
escala("n=100", 100, lambda: somar(list(range(100))))
escala("n=2000", 2000, lambda: somar(list(range(2000))))
finalizar()
"#,
    )
    .unwrap();

    let rel = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("python".into()),
            file_override: Some(ex),
            modulo_override: Some("01_arrays_e_loops".into()),
        },
    )
    .unwrap();

    assert!(rel.compilacao_ok);
    assert!(rel.testes_aprovados);
    assert_eq!(rel.total_testes, 3);
    assert_eq!(rel.ccn_modo, ModoCcn::Ast);
    assert_eq!(rel.ccn[0].ccn, Some(2));
    assert!(rel.restricoes_ast.is_empty());
    assert!(rel.observacao_escala.is_some());
    assert!(!rel.observacao_escala.as_ref().unwrap().bloqueante);

    // 2. Modo fundamentos violando proibição (`sum()`) -> detectado pelo AST lint
    let ex_viol = root.join("trilhas/python/exercicios/01_arrays_e_loops/exercicio_02.py");
    std::fs::write(
        &ex_viol,
        r#"from beremiz_sdk import iniciar, resultado, finalizar

def somar(numeros: list[int]) -> int:
    return sum(numeros)

iniciar(arquivo_fonte=__file__, limite_ccn=3, metodos=["somar"], modo="fundamentos")
resultado("comum", 6, somar([1, 2, 3]))
finalizar()
"#,
    )
    .unwrap();

    let rel_viol = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("python".into()),
            file_override: Some(ex_viol),
            modulo_override: Some("01_arrays_e_loops".into()),
        },
    )
    .unwrap();
    assert!(!rel_viol.restricoes_ast.is_empty());
    assert_eq!(rel_viol.restricoes_ast[0].simbolo, "sum");

    // 3. Modo vida_real usando `sum()` -> restrições desligadas!
    let vr = root.join("trilhas/python/vida_real/01_arrays_e_loops/pratica_01.py");
    std::fs::create_dir_all(vr.parent().unwrap()).unwrap();
    std::fs::write(
        &vr,
        r#"from beremiz_sdk import iniciar, resultado, finalizar

def total_carrinho(itens: list[int]) -> int:
    return sum(itens)

iniciar(arquivo_fonte=__file__, limite_ccn=3, metodos=["total_carrinho"], modo="vida_real")
resultado("carrinho", 150, total_carrinho([50, 100]))
finalizar()
"#,
    )
    .unwrap();

    let rel_vr = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("python".into()),
            file_override: Some(vr),
            modulo_override: Some("01_arrays_e_loops".into()),
        },
    )
    .unwrap();
    assert!(rel_vr.testes_aprovados);
    assert_eq!(rel_vr.modo, ModoExercicio::VidaReal);
    assert!(rel_vr.restricoes_ast.is_empty());
}

#[test]
fn ponta_a_ponta_cpp() {
    let tmp = preparar_workspace_temporario();
    let root = tmp.path();

    let p = pack::carregar_pack(root, "cpp").unwrap();
    if !pack::executar_doctor(&p.pack).disponivel {
        return;
    }

    init::inicializar_trilha(root, "cpp").unwrap();
    let ex = root.join("trilhas/cpp/exercicios/01_arrays_e_loops/exercicio_01.cpp");
    std::fs::create_dir_all(ex.parent().unwrap()).unwrap();
    std::fs::write(
        &ex,
        r#"#include "beremiz_sdk.hpp"
#include <vector>

int somar(const std::vector<int>& numeros) {
    int total = 0;
    for (int n : numeros) {
        total += n;
    }
    return total;
}

int main() {
    beremiz::iniciar(__FILE__, 3, {"somar"});
    beremiz::resultado("comum", 15, somar({1, 2, 3, 4, 5}));
    beremiz::resultado("vazio", 0, somar({}));
    beremiz::finalizar();
    return 0;
}
"#,
    )
    .unwrap();

    let rel = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("cpp".into()),
            file_override: Some(ex),
            modulo_override: Some("01_arrays_e_loops".into()),
        },
    )
    .unwrap();
    assert!(rel.compilacao_ok, "erro cpp: {:?}", rel.erro_compilacao);
    assert!(rel.testes_aprovados);
    assert_eq!(rel.ccn[0].ccn, Some(2));
}

#[test]
fn ponta_a_ponta_java() {
    let tmp = preparar_workspace_temporario();
    let root = tmp.path();

    let p = pack::carregar_pack(root, "java").unwrap();
    if !pack::executar_doctor(&p.pack).disponivel {
        return;
    }

    init::inicializar_trilha(root, "java").unwrap();
    let ex = root.join("trilhas/java/src/main/java/exercicios/arrays_e_loops/Exercicio01.java");
    std::fs::create_dir_all(ex.parent().unwrap()).unwrap();
    std::fs::write(
        &ex,
        r#"package exercicios.arrays_e_loops;

import util.Testar;

public class Exercicio01 {
    public static int somar(int[] numeros) {
        int total = 0;
        for (int n : numeros) {
            total += n;
        }
        return total;
    }

    public static void main(String[] args) {
        Testar.iniciar("Exercicio01.java", 3, "somar");
        Testar.resultado("comum", 15, somar(new int[] {1, 2, 3, 4, 5}));
        Testar.resultado("vazio", 0, somar(new int[] {}));
        Testar.finalizar();
    }
}
"#,
    )
    .unwrap();

    let rel = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("java".into()),
            file_override: Some(ex),
            modulo_override: Some("01_arrays_e_loops".into()),
        },
    )
    .unwrap();
    assert!(rel.compilacao_ok, "erro java: {:?}", rel.erro_compilacao);
    assert!(rel.testes_aprovados, "erro exec java: {:?}", rel.erro_execucao);
    assert_eq!(rel.ccn[0].ccn, Some(2));
}

#[test]
fn ponta_a_ponta_typescript_e_javascript() {
    let tmp = preparar_workspace_temporario();
    let root = tmp.path();

    let p = pack::carregar_pack(root, "typescript").unwrap();
    if !pack::executar_doctor(&p.pack).disponivel {
        return;
    }

    // TypeScript
    init::inicializar_trilha(root, "typescript").unwrap();
    let ex_ts = root.join("trilhas/typescript/exercicios/01_arrays_e_loops/Exercicio01.ts");
    std::fs::create_dir_all(ex_ts.parent().unwrap()).unwrap();
    std::fs::write(
        &ex_ts,
        r#"import { iniciar, resultado, finalizar } from "../../src/util/index.ts";

export function somar(numeros: readonly number[]): number {
  let total = 0;
  for (const n of numeros) {
    total += n;
  }
  return total;
}

iniciar({ arquivoFonte: import.meta.url, limiteCiclomatico: 3, metodos: ["somar"] });
resultado("comum", 15, somar([1, 2, 3, 4, 5]));
resultado("vazio", 0, somar([]));
finalizar();
"#,
    )
    .unwrap();

    let rel_ts = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("typescript".into()),
            file_override: Some(ex_ts),
            modulo_override: Some("01_arrays_e_loops".into()),
        },
    )
    .unwrap();
    assert!(rel_ts.testes_aprovados, "erro ts: {:?}", rel_ts.erro_execucao);
    assert_eq!(rel_ts.ccn[0].ccn, Some(2));

    // JavaScript
    init::inicializar_trilha(root, "javascript").unwrap();
    let ex_js = root.join("trilhas/javascript/exercicios/01_arrays_e_loops/Exercicio01.js");
    std::fs::create_dir_all(ex_js.parent().unwrap()).unwrap();
    std::fs::write(
        &ex_js,
        r#"import { iniciar, resultado, finalizar } from "../../src/util/index.js";

export function somar(numeros) {
  let total = 0;
  for (const n of numeros) {
    total += n;
  }
  return total;
}

iniciar({ arquivoFonte: import.meta.url, limiteCiclomatico: 3, metodos: ["somar"] });
resultado("comum", 15, somar([1, 2, 3, 4, 5]));
resultado("vazio", 0, somar([]));
finalizar();
"#,
    )
    .unwrap();

    let rel_js = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("javascript".into()),
            file_override: Some(ex_js),
            modulo_override: Some("01_arrays_e_loops".into()),
        },
    )
    .unwrap();
    assert!(rel_js.compilacao_ok);
    assert!(rel_js.testes_aprovados, "erro js: {:?}", rel_js.erro_execucao);
    assert_eq!(rel_js.ccn[0].ccn, Some(2));
}

#[test]
fn ponta_a_ponta_tier2_universal_heuristico() {
    let tmp = preparar_workspace_temporario();
    let root = tmp.path();

    // Simula um pack Tier 2 universal criado sob demanda em .beremiz/linguagens-locais/minilang/
    // (usando python como interpretador só para rodar em qualquer SO, mas com gramatica_ccn="heuristico")
    let py = pack::carregar_pack(root, "python").unwrap();
    if !pack::executar_doctor(&py.pack).disponivel {
        return;
    }

    let local_pack_dir = root.join(".beremiz/linguagens-locais/minilang");
    std::fs::create_dir_all(&local_pack_dir).unwrap();
    std::fs::write(
        local_pack_dir.join("pack.json"),
        r##"{
  "id": "minilang",
  "nome": "MiniLang Universal",
  "tier": "universal",
  "extensoes": [".mlg"],
  "gramatica_ccn": "heuristico",
  "doctor": { "comando": "python", "args": ["--version"] },
  "run": { "comando": "python", "args": ["{file}"] },
  "ccn_heuristico": {
    "comentario_linha": "#",
    "palavras_decisao": ["if", "for", "while", "and", "or"]
  }
}"##,
    )
    .unwrap();

    init::inicializar_trilha(root, "minilang").unwrap();
    let ex = root.join("trilhas/minilang/exercicios/01_arrays_e_loops/ex01.mlg");
    std::fs::create_dir_all(ex.parent().unwrap()).unwrap();
    std::fs::write(
        &ex,
        r#"def contar_pares(nums):
    total = 0
    for n in nums:
        if n % 2 == 0:
            total += 1
    return total

print('BEREMIZ_EVENT {"tipo":"inicio","arquivo":"ex01.mlg","limite_ccn":4,"metodos":["contar_pares"]}')
print('BEREMIZ_EVENT {"tipo":"teste","caso":"pares","esperado":"2","obtido":"' + str(contar_pares([1,2,3,4])) + '","passou":true}')
print('BEREMIZ_EVENT {"tipo":"fim"}')
"#,
    )
    .unwrap();

    let rel = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("minilang".into()),
            file_override: Some(ex),
            modulo_override: Some("01_arrays_e_loops".into()),
        },
    )
    .unwrap();

    assert!(rel.testes_aprovados);
    assert_eq!(rel.ccn_modo, ModoCcn::Heuristico);
    assert_eq!(rel.ccn[0].ccn, Some(3));
    assert!(rel.ccn[0].classificacao.contains("heuristico"));
}

#[test]
fn ponta_a_ponta_scaffold_new_cria_workspace_limpo_sem_engine() {
    let tmp = tempfile::tempdir().unwrap();
    let destino = tmp.path().join("meu-beremiz");

    let res = beremiz_engine::scaffold::criar_workspace(
        &destino,
        false,
        beremiz_engine::agents::AgenteAlvo::Opencode,
    )
    .unwrap();
    assert!(res.arquivos_criados > 25);
    assert_eq!(res.agente, "opencode");
    assert!(destino.join("opencode.json").is_file());

    // Deve conter tudo que o aluno precisa, mas NÃO o código-fonte engine/ nem .ai-memory.toml
    assert!(destino.join("AGENTS.md").is_file());
    assert!(destino.join("PROGRESSO.md").is_file());
    assert!(destino.join(".agents/skills/continuar/SKILL.md").is_file());
    assert!(destino.join(".agents/skills/vida-real/SKILL.md").is_file());
    assert!(destino.join(".beremiz/curriculo/roadmap.json").is_file());
    assert!(destino.join(".beremiz/linguagens/python/pack.json").is_file());
    assert!(destino.join(".beremiz/estado.json").is_file());
    assert!(destino.join("scripts/beremiz.ps1").is_file());
    assert!(!destino.join("engine").exists());
    assert!(!destino.join(".ai-memory.toml").exists());

    // Recusa sobrescrever diretório não-vazio sem --force
    assert!(beremiz_engine::scaffold::criar_workspace(
        &destino,
        false,
        beremiz_engine::agents::AgenteAlvo::Padrao
    )
    .is_err());

    // Estado inicial deve ser aguardando-configuracao (trilha_ativa == None)
    let st = state::carregar_estado(&destino).unwrap();
    assert!(st.trilha_ativa.is_none());
}

#[test]
fn ponta_a_ponta_update_preserva_estado_e_trilhas() {
    let tmp = tempfile::tempdir().unwrap();
    let destino = tmp.path().join("meu-beremiz");

    beremiz_engine::scaffold::criar_workspace(
        &destino,
        false,
        beremiz_engine::agents::AgenteAlvo::Opencode,
    )
    .unwrap();

    // Simula progresso e solução do aluno + alteração antiga em AGENTS.md
    let estado_custom = "{\n  \"versao_schema\": 1,\n  \"trilha_ativa\": \"python\",\n  \"trilhas\": {}\n}\n";
    std::fs::write(destino.join(".beremiz/estado.json"), estado_custom).unwrap();
    let ex_aluno = destino.join("trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py");
    std::fs::create_dir_all(ex_aluno.parent().unwrap()).unwrap();
    std::fs::write(&ex_aluno, "# codigo do aluno").unwrap();
    std::fs::write(destino.join("AGENTS.md"), "# versao antiga").unwrap();

    // Dry-run detecta alteração mas não escreve
    let dry = beremiz_engine::scaffold::atualizar_workspace(&destino, true).unwrap();
    assert!(dry.atualizados.contains(&"AGENTS.md".to_string()));
    assert_eq!(std::fs::read_to_string(destino.join("AGENTS.md")).unwrap(), "# versao antiga");

    // Update real restaura AGENTS.md mas preserva estado.json, trilhas/ e opencode.json
    let real = beremiz_engine::scaffold::atualizar_workspace(&destino, false).unwrap();
    assert!(real.atualizados.contains(&"AGENTS.md".to_string()));
    assert_ne!(std::fs::read_to_string(destino.join("AGENTS.md")).unwrap(), "# versao antiga");
    assert_eq!(std::fs::read_to_string(destino.join(".beremiz/estado.json")).unwrap(), estado_custom);
    assert_eq!(std::fs::read_to_string(&ex_aluno).unwrap(), "# codigo do aluno");
    assert!(destino.join("opencode.json").is_file());
}

