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

    // Simula progresso, solução do aluno, SDK desatualizado e alteração antiga em AGENTS.md
    let estado_custom = "{\n  \"versao_schema\": 1,\n  \"trilha_ativa\": \"python\",\n  \"trilhas\": {}\n}\n";
    std::fs::write(destino.join(".beremiz/estado.json"), estado_custom).unwrap();
    let ex_aluno = destino.join("trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py");
    std::fs::create_dir_all(ex_aluno.parent().unwrap()).unwrap();
    std::fs::write(&ex_aluno, "# codigo do aluno").unwrap();
    let sdk_antigo = destino.join("trilhas/python/beremiz_sdk.py");
    std::fs::write(&sdk_antigo, "# sdk antigo sem carregar_solucao").unwrap();
    std::fs::write(destino.join("AGENTS.md"), "# versao antiga").unwrap();
    std::fs::write(destino.join("README.md"), "# meu readme personalizado").unwrap();

    // Converte um arquivo de skill para CRLF: update não deve marcá-lo como alterado
    let skill_path = destino.join(".agents/skills/continuar/SKILL.md");
    let skill_lf = std::fs::read_to_string(&skill_path)
        .unwrap()
        .replace("\r\n", "\n");
    std::fs::write(&skill_path, skill_lf.replace('\n', "\r\n")).unwrap();

    // Dry-run detecta alteração real mas ignora CRLF e README personalizado
    let dry = beremiz_engine::scaffold::atualizar_workspace(&destino, true, false).unwrap();
    assert!(dry.atualizados.contains(&"AGENTS.md".to_string()));
    assert!(dry
        .atualizados
        .contains(&"trilhas/python/beremiz_sdk.py".to_string()));
    assert!(!dry
        .atualizados
        .contains(&".agents/skills/continuar/SKILL.md".to_string()));
    assert!(!dry.atualizados.contains(&"README.md".to_string()));
    assert_eq!(std::fs::read_to_string(destino.join("AGENTS.md")).unwrap(), "# versao antiga");
    assert_eq!(
        std::fs::read_to_string(&sdk_antigo).unwrap(),
        "# sdk antigo sem carregar_solucao"
    );

    // Update real restaura AGENTS.md e SDK da trilha, mas preserva progresso, README, exercícios e opencode.json
    let real = beremiz_engine::scaffold::atualizar_workspace(&destino, false, false).unwrap();
    assert!(real.atualizados.contains(&"AGENTS.md".to_string()));
    assert!(real
        .atualizados
        .contains(&"trilhas/python/beremiz_sdk.py".to_string()));
    assert!(!real
        .atualizados
        .contains(&".agents/skills/continuar/SKILL.md".to_string()));
    assert!(!real.atualizados.contains(&"README.md".to_string()));
    assert_ne!(std::fs::read_to_string(destino.join("AGENTS.md")).unwrap(), "# versao antiga");
    assert_eq!(
        std::fs::read_to_string(destino.join("README.md")).unwrap(),
        "# meu readme personalizado"
    );
    assert!(std::fs::read_to_string(&sdk_antigo)
        .unwrap()
        .contains("def carregar_solucao"));
    assert!(destino.join("trilhas/python/testes").is_dir());
    let st_apos = state::carregar_estado(&destino).unwrap();
    assert_eq!(st_apos.trilha_ativa.as_deref(), Some("python"));
    assert_eq!(
        st_apos.versao_plataforma.as_deref(),
        Some(beremiz_engine::scaffold::VERSAO_MOTOR)
    );
    assert_eq!(std::fs::read_to_string(&ex_aluno).unwrap(), "# codigo do aluno");
    assert!(destino.join("opencode.json").is_file());

    // Simula workspace criado em versão mais nova (9.9.9): downgrade deve ser bloqueado sem --force
    let mut st_futuro = st_apos;
    st_futuro.versao_plataforma = Some("9.9.9".to_string());
    state::salvar_estado(&destino, &st_futuro).unwrap();

    let err_downgrade =
        beremiz_engine::scaffold::atualizar_workspace(&destino, false, false).unwrap_err();
    assert!(err_downgrade.contains("downgrade bloqueado"));
    assert!(err_downgrade.contains("9.9.9"));

    // Com --force, permite sobrescrever explicitamente
    let forcado = beremiz_engine::scaffold::atualizar_workspace(&destino, false, true).unwrap();
    assert_eq!(forcado.versao_anterior.as_deref(), Some("9.9.9"));
    assert_eq!(
        state::carregar_estado(&destino)
            .unwrap()
            .versao_plataforma
            .as_deref(),
        Some(beremiz_engine::scaffold::VERSAO_MOTOR)
    );
}

#[test]
fn ponta_a_ponta_testes_separados_python_sem_falso_positivo_ast() {
    let tmp = preparar_workspace_temporario();
    let root = tmp.path();

    let p = pack::carregar_pack(root, "python").unwrap();
    if !pack::executar_doctor(&p.pack).disponivel {
        return;
    }

    init::inicializar_trilha(root, "python").unwrap();
    assert!(root.join("trilhas/python/testes").is_dir());

    let sol = root.join("trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py");
    std::fs::create_dir_all(sol.parent().unwrap()).unwrap();
    std::fs::write(
        &sol,
        r#""""
Exercício 01 — Soma de positivos
"""


def somar_positivos(numeros: list[int]) -> int:
    total = 0
    for n in numeros:
        if n > 0:
            total += n
    return total
"#,
    )
    .unwrap();

    // O arquivo de testes usa sum() intencionalmente para montar caso esperado:
    // o lint AST deve ignorar o arquivo de testes e analisar apenas a solução do aluno.
    let teste = root.join("trilhas/python/testes/01_arrays_e_loops/test_exercicio_01.py");
    std::fs::create_dir_all(teste.parent().unwrap()).unwrap();
    std::fs::write(
        &teste,
        r#"from beremiz_sdk import carregar_solucao, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_01.py")

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_01.py",
    limite_ccn=4,
    metodos=["somar_positivos"],
    modo="fundamentos",
)
resultado("comum", sum([1, 2, 3]), sol.somar_positivos([1, -5, 2, 0, 3]))
resultado("vazio", 0, sol.somar_positivos([]))
finalizar()
"#,
    )
    .unwrap();

    // Rodando a partir do arquivo do aluno
    let rel = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("python".into()),
            file_override: Some(sol.clone()),
            modulo_override: None,
        },
    )
    .unwrap();

    assert!(rel.compilacao_ok, "erro compilacao: {:?}", rel.erro_compilacao);
    assert!(rel.testes_aprovados);
    assert_eq!(rel.total_testes, 2);
    assert_eq!(
        rel.arquivo,
        "trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py"
    );
    assert_eq!(
        rel.arquivo_teste.as_deref(),
        Some("trilhas/python/testes/01_arrays_e_loops/test_exercicio_01.py")
    );
    assert_eq!(rel.ccn_modo, ModoCcn::Ast);
    assert_eq!(rel.ccn[0].ccn, Some(3));
    assert!(rel.restricoes_ast.is_empty());

    // Rodando diretamente o arquivo de testes também resolve a solução para CCN e AST
    let rel_via_teste = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("python".into()),
            file_override: Some(teste),
            modulo_override: None,
        },
    )
    .unwrap();

    assert!(rel_via_teste.testes_aprovados);
    assert_eq!(
        rel_via_teste.arquivo,
        "trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py"
    );
    assert_eq!(rel_via_teste.ccn[0].ccn, Some(3));
    assert!(rel_via_teste.restricoes_ast.is_empty());
}

#[test]
fn ponta_a_ponta_testes_separados_ts_js_java_e_cpp() {
    let tmp = preparar_workspace_temporario();
    let root = tmp.path();

    // TypeScript
    if pack::executar_doctor(&pack::carregar_pack(root, "typescript").unwrap().pack).disponivel {
        init::inicializar_trilha(root, "typescript").unwrap();
        let sol = root.join("trilhas/typescript/exercicios/01_arrays_e_loops/Exercicio01.ts");
        let teste = root.join("trilhas/typescript/testes/01_arrays_e_loops/Exercicio01.test.ts");
        std::fs::create_dir_all(sol.parent().unwrap()).unwrap();
        std::fs::create_dir_all(teste.parent().unwrap()).unwrap();
        std::fs::write(
            &sol,
            r#"export function somar(nums: readonly number[]): number {
  let total = 0;
  for (const n of nums) {
    total += n;
  }
  return total;
}
"#,
        )
        .unwrap();
        std::fs::write(
            &teste,
            r#"import { finalizar, iniciar, resultado } from "../../src/util/index.ts";
import { somar } from "../../exercicios/01_arrays_e_loops/Exercicio01.ts";

iniciar({
  arquivoFonte: "exercicios/01_arrays_e_loops/Exercicio01.ts",
  limiteCiclomatico: 3,
  metodos: ["somar"],
  modo: "fundamentos",
});
resultado("comum", [1, 2, 3].reduce((a, b) => a + b, 0), somar([1, 2, 3]));
resultado("vazio", 0, somar([]));
finalizar();
"#,
        )
        .unwrap();

        let rel = runner::executar_exercicio(
            root,
            &OpcoesRun {
                lang_override: Some("typescript".into()),
                file_override: Some(sol),
                modulo_override: None,
            },
        )
        .unwrap();
        assert!(rel.testes_aprovados, "erro ts: {:?}", rel.erro_execucao);
        assert_eq!(rel.ccn[0].ccn, Some(2));
        assert!(rel.restricoes_ast.is_empty());
        assert_eq!(
            rel.arquivo_teste.as_deref(),
            Some("trilhas/typescript/testes/01_arrays_e_loops/Exercicio01.test.ts")
        );
    }

    // JavaScript
    if pack::executar_doctor(&pack::carregar_pack(root, "javascript").unwrap().pack).disponivel {
        init::inicializar_trilha(root, "javascript").unwrap();
        let sol = root.join("trilhas/javascript/exercicios/01_arrays_e_loops/Exercicio01.js");
        let teste = root.join("trilhas/javascript/testes/01_arrays_e_loops/Exercicio01.test.js");
        std::fs::create_dir_all(sol.parent().unwrap()).unwrap();
        std::fs::create_dir_all(teste.parent().unwrap()).unwrap();
        std::fs::write(
            &sol,
            r#"export function somar(nums) {
  let total = 0;
  for (const n of nums) {
    total += n;
  }
  return total;
}
"#,
        )
        .unwrap();
        std::fs::write(
            &teste,
            r#"import { finalizar, iniciar, resultado } from "../../src/util/index.js";
import { somar } from "../../exercicios/01_arrays_e_loops/Exercicio01.js";

iniciar({
  arquivoFonte: "exercicios/01_arrays_e_loops/Exercicio01.js",
  limiteCiclomatico: 3,
  metodos: ["somar"],
  modo: "fundamentos",
});
resultado("comum", 6, somar([1, 2, 3]));
finalizar();
"#,
        )
        .unwrap();

        let rel = runner::executar_exercicio(
            root,
            &OpcoesRun {
                lang_override: Some("javascript".into()),
                file_override: Some(sol),
                modulo_override: None,
            },
        )
        .unwrap();
        assert!(rel.compilacao_ok);
        assert!(rel.testes_aprovados);
        assert_eq!(rel.ccn[0].ccn, Some(2));
        assert!(rel.restricoes_ast.is_empty());
    }

    // Java
    if pack::executar_doctor(&pack::carregar_pack(root, "java").unwrap().pack).disponivel {
        init::inicializar_trilha(root, "java").unwrap();
        let sol = root.join("trilhas/java/src/main/java/exercicios/arrays_e_loops/Exercicio01.java");
        let teste =
            root.join("trilhas/java/src/test/java/exercicios/arrays_e_loops/Exercicio01Test.java");
        std::fs::create_dir_all(sol.parent().unwrap()).unwrap();
        std::fs::create_dir_all(teste.parent().unwrap()).unwrap();
        std::fs::write(
            &sol,
            r#"package exercicios.arrays_e_loops;

public class Exercicio01 {
    public static int somar(int[] numeros) {
        int total = 0;
        for (int n : numeros) {
            total += n;
        }
        return total;
    }
}
"#,
        )
        .unwrap();
        std::fs::write(
            &teste,
            r#"package exercicios.arrays_e_loops;

import util.Testar;

public class Exercicio01Test {
    public static void main(String[] args) {
        Testar.iniciar("src/main/java/exercicios/arrays_e_loops/Exercicio01.java", 3, "somar");
        Testar.resultado("comum", 15, Exercicio01.somar(new int[] {1, 2, 3, 4, 5}));
        Testar.resultado("vazio", 0, Exercicio01.somar(new int[] {}));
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
                file_override: Some(sol),
                modulo_override: Some("01_arrays_e_loops".into()),
            },
        )
        .unwrap();
        assert!(rel.compilacao_ok, "erro java: {:?}", rel.erro_compilacao);
        assert!(rel.testes_aprovados, "erro exec java: {:?}", rel.erro_execucao);
        assert_eq!(rel.ccn[0].ccn, Some(2));
        assert!(rel.restricoes_ast.is_empty());
        assert_eq!(
            rel.arquivo_teste.as_deref(),
            Some("trilhas/java/src/test/java/exercicios/arrays_e_loops/Exercicio01Test.java")
        );
    }

    // C++
    if pack::executar_doctor(&pack::carregar_pack(root, "cpp").unwrap().pack).disponivel {
        init::inicializar_trilha(root, "cpp").unwrap();
        let sol = root.join("trilhas/cpp/exercicios/01_arrays_e_loops/exercicio_01.cpp");
        let teste = root.join("trilhas/cpp/testes/01_arrays_e_loops/test_exercicio_01.cpp");
        std::fs::create_dir_all(sol.parent().unwrap()).unwrap();
        std::fs::create_dir_all(teste.parent().unwrap()).unwrap();
        std::fs::write(
            &sol,
            r#"#pragma once
#include <vector>

inline int somar(const std::vector<int>& numeros) {
    int total = 0;
    for (int n : numeros) {
        total += n;
    }
    return total;
}
"#,
        )
        .unwrap();
        std::fs::write(
            &teste,
            r#"#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_01.cpp"

int main() {
    beremiz::iniciar("exercicios/01_arrays_e_loops/exercicio_01.cpp", 3, {"somar"});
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
                file_override: Some(sol),
                modulo_override: None,
            },
        )
        .unwrap();
        assert!(rel.compilacao_ok, "erro cpp: {:?}", rel.erro_compilacao);
        assert!(rel.testes_aprovados);
        assert_eq!(rel.ccn[0].ccn, Some(2));
        assert!(rel.restricoes_ast.is_empty());
        assert_eq!(
            rel.arquivo_teste.as_deref(),
            Some("trilhas/cpp/testes/01_arrays_e_loops/test_exercicio_01.cpp")
        );
    }
}

#[test]
fn reprova_e_exibe_erro_quando_excecao_interrompe_apos_primeiro_teste_passar() {
    let tmp = preparar_workspace_temporario();
    let root = tmp.path();

    let p = pack::carregar_pack(root, "python").unwrap();
    if !pack::executar_doctor(&p.pack).disponivel {
        return;
    }

    init::inicializar_trilha(root, "python").unwrap();
    let sol = root.join("trilhas/python/exercicios/01_arrays_e_loops/exercicio_07.py");
    let teste = root.join("trilhas/python/testes/01_arrays_e_loops/test_exercicio_07.py");
    std::fs::create_dir_all(sol.parent().unwrap()).unwrap();
    std::fs::create_dir_all(teste.parent().unwrap()).unwrap();

    std::fs::write(
        &sol,
        r#"def contar_subidas(valores: list[int]) -> int:
    if not valores:
        return 0
    return valores[10]
"#,
    )
    .unwrap();
    std::fs::write(
        &teste,
        r#"from beremiz_sdk import carregar_solucao, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_07.py")
iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_07.py",
    limite_ccn=4,
    metodos=["contar_subidas"],
    modo="fundamentos",
)
resultado("lista vazia", 0, sol.contar_subidas([]))
resultado("um elemento", 0, sol.contar_subidas([5]))
finalizar()
"#,
    )
    .unwrap();

    let rel = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("python".into()),
            file_override: Some(sol),
            modulo_override: None,
        },
    )
    .unwrap();

    assert!(rel.compilacao_ok);
    assert!(!rel.execucao_ok);
    assert!(!rel.testes_aprovados);
    assert_eq!(rel.total_testes, 1);
    assert_eq!(rel.ccn[0].status, "SKIP");
    let erro = rel.erro_execucao.as_deref().unwrap_or("");
    assert!(erro.contains("IndexError"));
    assert!(!erro.contains("BEREMIZ_EVENT"));

    let humano = runner::formatar_relatorio_humano(&rel, false);
    assert!(humano.contains("RESUMO  FAIL"));
    assert!(humano.contains("EXECUCAO: INTERROMPIDA"));
    assert!(humano.contains("IndexError"));
}

#[test]
fn nao_trava_com_stdout_grande_e_exibe_debug_limitado() {
    let tmp = preparar_workspace_temporario();
    let root = tmp.path();

    let p = pack::carregar_pack(root, "python").unwrap();
    if !pack::executar_doctor(&p.pack).disponivel {
        return;
    }

    init::inicializar_trilha(root, "python").unwrap();
    let sol = root.join("trilhas/python/exercicios/01_arrays_e_loops/exercicio_08.py");
    let teste = root.join("trilhas/python/testes/01_arrays_e_loops/test_exercicio_08.py");
    std::fs::create_dir_all(sol.parent().unwrap()).unwrap();
    std::fs::create_dir_all(teste.parent().unwrap()).unwrap();

    // Imprime ~200 KB no stdout (acima do buffer de pipe do SO) para garantir ausência de deadlock
    std::fs::write(
        &sol,
        r#"def eco(n: int) -> int:
    for i in range(n):
        print(f"debug linha {i}: " + "x" * 60)
    return n
"#,
    )
    .unwrap();
    std::fs::write(
        &teste,
        r#"from beremiz_sdk import carregar_solucao, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_08.py")
iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_08.py",
    limite_ccn=3,
    metodos=["eco"],
    modo="fundamentos",
)
resultado("muito stdout", 3000, sol.eco(3000))
finalizar()
"#,
    )
    .unwrap();

    let rel = runner::executar_exercicio(
        root,
        &OpcoesRun {
            lang_override: Some("python".into()),
            file_override: Some(sol),
            modulo_override: None,
        },
    )
    .unwrap();

    assert!(rel.execucao_ok);
    assert!(rel.testes_aprovados);
    assert_eq!(rel.linhas_debug.len(), 3000);
    let humano = runner::formatar_relatorio_humano(&rel, false);
    assert!(humano.contains("Debug (stdout):"));
    assert!(humano.contains("linhas de debug omitidas"));
}

