#!/usr/bin/env sh
# Launcher cross-platform do Beremiz para Linux e macOS
set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
ROOT_DIR="$(dirname -- "$SCRIPT_DIR")"
BIN_DIR="$ROOT_DIR/.beremiz/bin"
CACHED_BIN="$BIN_DIR/beremiz-engine"
LOCAL_RELEASE="$ROOT_DIR/engine/target/release/beremiz-engine"
LOCAL_DEBUG="$ROOT_DIR/engine/target/debug/beremiz-engine"
CARGO_TOML="$ROOT_DIR/engine/Cargo.toml"
VERSION="${BEREMIZ_ENGINE_VERSION:-latest}"
REPO="${BEREMIZ_REPO:-diasgarcia/beremiz}"

resolve_engine() {
  if [ -x "$CACHED_BIN" ]; then
    printf '%s\n' "$CACHED_BIN"
    return 0
  fi
  if [ -x "$LOCAL_RELEASE" ]; then
    printf '%s\n' "$LOCAL_RELEASE"
    return 0
  fi
  if [ -x "$LOCAL_DEBUG" ]; then
    printf '%s\n' "$LOCAL_DEBUG"
    return 0
  fi
  if command -v beremiz-engine >/dev/null 2>&1; then
    command -v beremiz-engine
    return 0
  fi
  if command -v beremiz >/dev/null 2>&1; then
    command -v beremiz
    return 0
  fi

  if command -v cargo >/dev/null 2>&1 && [ -f "$CARGO_TOML" ] && [ -z "${BEREMIZ_DOWNLOAD_ONLY:-}" ]; then
    printf '[beremiz] Compilando motor local (primeira execucao)...\n' >&2
    (cd "$ROOT_DIR/engine" && cargo build --release) >&2
    mkdir -p "$BIN_DIR"
    cp "$LOCAL_RELEASE" "$CACHED_BIN"
    chmod +x "$CACHED_BIN"
    printf '%s\n' "$CACHED_BIN"
    return 0
  fi

  OS="$(uname -s | tr '[:upper:]' '[:lower:]')"
  ARCH_RAW="$(uname -m)"
  case "$OS" in
    linux) OS_NAME="linux" ;;
    darwin) OS_NAME="macos" ;;
    *) printf '[beremiz] Sistema operacional nao suportado: %s\n' "$OS" >&2; exit 1 ;;
  esac
  case "$ARCH_RAW" in
    x86_64|amd64) ARCH_NAME="x86_64" ;;
    arm64|aarch64) ARCH_NAME="aarch64" ;;
    *) printf '[beremiz] Arquitetura nao suportada: %s\n' "$ARCH_RAW" >&2; exit 1 ;;
  esac

  ASSET="beremiz-engine-${OS_NAME}-${ARCH_NAME}"
  if [ "$VERSION" = "latest" ]; then
    BASE_URL="https://github.com/${REPO}/releases/latest/download"
  else
    BASE_URL="https://github.com/${REPO}/releases/download/${VERSION}"
  fi

  mkdir -p "$BIN_DIR"
  printf '[beremiz] Baixando motor (%s)...\n' "$ASSET" >&2
  curl -fsSL "${BASE_URL}/${ASSET}" -o "$CACHED_BIN"
  chmod +x "$CACHED_BIN"

  if SHA_CONTENT="$(curl -fsSL "${BASE_URL}/${ASSET}.sha256" 2>/dev/null || true)" && [ -n "$SHA_CONTENT" ]; then
    EXPECTED="$(printf '%s' "$SHA_CONTENT" | awk '{print tolower($1)}')"
    if command -v sha256sum >/dev/null 2>&1; then
      ACTUAL="$(sha256sum "$CACHED_BIN" | awk '{print tolower($1)}')"
    elif command -v shasum >/dev/null 2>&1; then
      ACTUAL="$(shasum -a 256 "$CACHED_BIN" | awk '{print tolower($1)}')"
    else
      ACTUAL="$EXPECTED"
    fi
    if [ "$EXPECTED" != "$ACTUAL" ]; then
      rm -f "$CACHED_BIN"
      printf '[beremiz] Checksum SHA-256 invalido para %s.\n' "$ASSET" >&2
      exit 1
    fi
  fi

  printf '%s\n' "$CACHED_BIN"
}

ENGINE_BIN="$(resolve_engine)"
exec "$ENGINE_BIN" --root "$ROOT_DIR" "$@"
