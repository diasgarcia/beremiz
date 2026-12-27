# Launcher cross-platform do Beremiz para Windows (PowerShell 5.1+)
$ErrorActionPreference = "Stop"

$RootDir = Split-Path -Parent $PSScriptRoot
$BinDir = Join-Path $RootDir ".beremiz\bin"
$CachedBin = Join-Path $BinDir "beremiz-engine.exe"
$LocalRelease = Join-Path $RootDir "engine\target\release\beremiz-engine.exe"
$LocalDebug = Join-Path $RootDir "engine\target\debug\beremiz-engine.exe"
$CargoToml = Join-Path $RootDir "engine\Cargo.toml"
$Version = if ($env:BEREMIZ_ENGINE_VERSION) { $env:BEREMIZ_ENGINE_VERSION } else { "latest" }
$Repo = if ($env:BEREMIZ_REPO) { $env:BEREMIZ_REPO } else { "diasgarcia/beremiz" }

function Resolve-EngineBin {
    if (Test-Path $CachedBin) {
        return $CachedBin
    }
    if (Test-Path $LocalRelease) {
        return $LocalRelease
    }
    if (Test-Path $LocalDebug) {
        return $LocalDebug
    }
    $globalBin = Get-Command beremiz-engine -ErrorAction SilentlyContinue
    if ($globalBin) {
        return $globalBin.Source
    }
    $globalNpm = Get-Command beremiz -ErrorAction SilentlyContinue
    if ($globalNpm) {
        return $globalNpm.Source
    }

    # Em máquina de desenvolvimento com Rust instalado, compila localmente
    $cargo = Get-Command cargo -ErrorAction SilentlyContinue
    if ($cargo -and (Test-Path $CargoToml) -and (-not $env:BEREMIZ_DOWNLOAD_ONLY)) {
        Write-Host "[beremiz] Compilando motor local (primeira execução)..." -ForegroundColor DarkGray
        Push-Location (Join-Path $RootDir "engine")
        try {
            & cargo build --release
            if ($LASTEXITCODE -ne 0) {
                throw "Falha ao compilar beremiz-engine via cargo."
            }
        } finally {
            Pop-Location
        }
        New-Item -ItemType Directory -Force -Path $BinDir | Out-Null
        Copy-Item $LocalRelease $CachedBin -Force
        return $CachedBin
    }

    # Em máquina de aluno sem Rust: baixa o binário pré-compilado da Release
    $arch = if ([System.Runtime.InteropServices.RuntimeInformation]::OSArchitecture -eq "Arm64") { "aarch64" } else { "x86_64" }
    $asset = "beremiz-engine-windows-$arch.exe"
    $baseUrl = if ($Version -eq "latest") {
        "https://github.com/$Repo/releases/latest/download"
    } else {
        "https://github.com/$Repo/releases/download/$Version"
    }

    New-Item -ItemType Directory -Force -Path $BinDir | Out-Null
    Write-Host "[beremiz] Baixando motor ($asset)..." -ForegroundColor DarkGray
    Invoke-WebRequest -Uri "$baseUrl/$asset" -OutFile $CachedBin

    # Verifica SHA-256 quando o manifesto estiver publicado na release
    $shaUrl = "$baseUrl/$asset.sha256"
    try {
        $expectedHash = ((Invoke-WebRequest -Uri $shaUrl -UseBasicParsing).Content.Trim().Split(" ")[0]).ToLowerInvariant()
        $actualHash = (Get-FileHash -Path $CachedBin -Algorithm SHA256).Hash.ToLowerInvariant()
        if ($expectedHash -and ($expectedHash -ne $actualHash)) {
            Remove-Item $CachedBin -Force -ErrorAction SilentlyContinue
            throw "Checksum SHA-256 inválido para $asset (esperado: $expectedHash, obtido: $actualHash)."
        }
    } catch {
        if ($_.Exception.Message -like "Checksum SHA-256 inválido*") {
            throw
        }
    }

    return $CachedBin
}

$EngineBin = Resolve-EngineBin
& $EngineBin --root $RootDir @args
exit $LASTEXITCODE
