#!/usr/bin/env node
"use strict";

const { spawnSync } = require("node:child_process");
const fs = require("node:fs");
const path = require("node:path");

const PLATFORM_MAP = {
  "win32-x64": {
    pkg: "@diasgarcia/beremiz-win32-x64",
    bin: "bin/beremiz-engine.exe",
  },
  "linux-x64": {
    pkg: "@diasgarcia/beremiz-linux-x64",
    bin: "bin/beremiz-engine",
  },
  "darwin-arm64": {
    pkg: "@diasgarcia/beremiz-darwin-arm64",
    bin: "bin/beremiz-engine",
  },
  "darwin-x64": {
    pkg: "@diasgarcia/beremiz-darwin-x64",
    bin: "bin/beremiz-engine",
  },
};

function resolveBinary() {
  if (process.env.BEREMIZ_ENGINE_BIN && fs.existsSync(process.env.BEREMIZ_ENGINE_BIN)) {
    return process.env.BEREMIZ_ENGINE_BIN;
  }

  const key = `${process.platform}-${process.arch}`;
  const entry = PLATFORM_MAP[key];
  if (!entry) {
    console.error(
      `[beremiz] Plataforma ainda não suportada via pacote npm pré-compilado: ${key}.\n` +
        "Você pode clonar https://github.com/diasgarcia/beremiz e compilar engine/ localmente com Rust."
    );
    process.exit(1);
  }

  try {
    const pkgJsonPath = require.resolve(`${entry.pkg}/package.json`);
    const binPath = path.join(path.dirname(pkgJsonPath), entry.bin);
    if (!fs.existsSync(binPath)) {
      throw new Error(`Binário ausente em ${binPath}`);
    }
    if (process.platform !== "win32") {
      try {
        fs.chmodSync(binPath, 0o755);
      } catch {
        // Ignora se o filesystem for somente leitura e o bit +x já estiver ativo.
      }
    }
    return binPath;
  } catch (err) {
    console.error(
      `[beremiz] Pacote nativo '${entry.pkg}' não encontrado para ${key}.\n` +
        "Verifique se optionalDependencies não foram ignoradas (--no-optional).\n" +
        `Detalhe: ${err.message}`
    );
    process.exit(1);
  }
}

const binPath = resolveBinary();
const result = spawnSync(binPath, process.argv.slice(2), {
  stdio: "inherit",
});

if (result.error) {
  console.error(`[beremiz] Falha ao executar ${binPath}: ${result.error.message}`);
  process.exit(1);
}

if (result.signal) {
  process.kill(process.pid, result.signal);
}

process.exit(result.status ?? 0);
