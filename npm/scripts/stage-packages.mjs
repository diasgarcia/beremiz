#!/usr/bin/env node
import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const repoRoot = path.resolve(__dirname, "..", "..");

const PLATFORMS = [
  {
    pkgName: "@diasgarcia/beremiz-win32-x64",
    dirName: "beremiz-win32-x64",
    os: "win32",
    cpu: "x64",
    artifact: "beremiz-engine-windows-x86_64.exe",
    binName: "beremiz-engine.exe",
  },
  {
    pkgName: "@diasgarcia/beremiz-linux-x64",
    dirName: "beremiz-linux-x64",
    os: "linux",
    cpu: "x64",
    artifact: "beremiz-engine-linux-x86_64",
    binName: "beremiz-engine",
  },
  {
    pkgName: "@diasgarcia/beremiz-darwin-arm64",
    dirName: "beremiz-darwin-arm64",
    os: "darwin",
    cpu: "arm64",
    artifact: "beremiz-engine-macos-aarch64",
    binName: "beremiz-engine",
  },
  {
    pkgName: "@diasgarcia/beremiz-darwin-x64",
    dirName: "beremiz-darwin-x64",
    os: "darwin",
    cpu: "x64",
    artifact: "beremiz-engine-macos-x86_64",
    binName: "beremiz-engine",
  },
];

function parseArgs(argv) {
  const args = { version: null, artifacts: null, out: path.join(repoRoot, "npm-dist"), allowMissing: false };
  for (let i = 0; i < argv.length; i += 1) {
    const flag = argv[i];
    if (flag === "--version") args.version = argv[++i];
    else if (flag === "--artifacts") args.artifacts = argv[++i];
    else if (flag === "--out") args.out = argv[++i];
    else if (flag === "--allow-missing") args.allowMissing = true;
    else if (flag === "--help" || flag === "-h") {
      console.log(
        "Uso: node npm/scripts/stage-packages.mjs --version <0.1.0> --artifacts <dir> [--out <dir>] [--allow-missing]"
      );
      process.exit(0);
    }
  }
  if (!args.version || !args.artifacts) {
    console.error("Erro: --version e --artifacts são obrigatórios.");
    process.exit(1);
  }
  args.version = args.version.replace(/^v/, "");
  return args;
}

const opts = parseArgs(process.argv.slice(2));
const artifactsDir = path.resolve(opts.artifacts);
const outDir = path.resolve(opts.out);

fs.rmSync(outDir, { recursive: true, force: true });
fs.mkdirSync(outDir, { recursive: true });

const stagedSubpackages = [];

for (const p of PLATFORMS) {
  const srcBin = path.join(artifactsDir, p.artifact);
  if (!fs.existsSync(srcBin)) {
    if (opts.allowMissing) {
      console.warn(`[stage] Aviso: artefato ausente (ignorado por --allow-missing): ${p.artifact}`);
      continue;
    }
    console.error(`[stage] Erro: artefato obrigatório não encontrado: ${srcBin}`);
    process.exit(1);
  }

  const pkgDir = path.join(outDir, p.dirName);
  const binDir = path.join(pkgDir, "bin");
  fs.mkdirSync(binDir, { recursive: true });

  const dstBin = path.join(binDir, p.binName);
  fs.copyFileSync(srcBin, dstBin);
  if (p.os !== "win32") {
    fs.chmodSync(dstBin, 0o755);
  }

  const pkgJson = {
    name: p.pkgName,
    version: opts.version,
    description: `Binário nativo do Beremiz para ${p.os} (${p.cpu}).`,
    license: "AGPL-3.0-only",
    repository: {
      type: "git",
      url: "https://github.com/diasgarcia/beremiz.git",
    },
    os: [p.os],
    cpu: [p.cpu],
    files: ["bin/"],
    preferUnplugged: true,
  };

  fs.writeFileSync(path.join(pkgDir, "package.json"), `${JSON.stringify(pkgJson, null, 2)}\n`, "utf8");
  stagedSubpackages.push(pkgDir);
  console.log(`[stage] Subpacote pronto: ${p.pkgName}@${opts.version}`);
}

// Empacota o pacote principal @diasgarcia/beremiz
const mainSrcDir = path.join(repoRoot, "npm", "beremiz");
const mainDstDir = path.join(outDir, "beremiz");
fs.mkdirSync(path.join(mainDstDir, "bin"), { recursive: true });

fs.copyFileSync(
  path.join(mainSrcDir, "bin", "beremiz.js"),
  path.join(mainDstDir, "bin", "beremiz.js")
);
fs.chmodSync(path.join(mainDstDir, "bin", "beremiz.js"), 0o755);
fs.copyFileSync(path.join(mainSrcDir, "README.md"), path.join(mainDstDir, "README.md"));

const mainPkg = JSON.parse(fs.readFileSync(path.join(mainSrcDir, "package.json"), "utf8"));
mainPkg.version = opts.version;
mainPkg.optionalDependencies = Object.fromEntries(
  PLATFORMS.map((p) => [p.pkgName, opts.version])
);
fs.writeFileSync(
  path.join(mainDstDir, "package.json"),
  `${JSON.stringify(mainPkg, null, 2)}\n`,
  "utf8"
);

console.log(`[stage] Pacote principal pronto: ${mainPkg.name}@${opts.version}`);
console.log(`[stage] Total de pacotes em ${outDir}: ${stagedSubpackages.length + 1}`);
