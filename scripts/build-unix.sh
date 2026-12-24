#!/usr/bin/env bash
# Compile Godot-FreeD pour Linux ou macOS (debug + release) et range les bibliothèques dans project/addons/godot-freed/bin/.
# Usage : ./scripts/build-unix.sh          (Linux)
#         ./scripts/build-unix.sh          (macOS : Xcode Command Line Tools requis)
set -euo pipefail
cd "$(dirname "$0")/.."

step() { printf '\n=== %s ===\n' "$1"; }
fail() { printf 'ERREUR : %s\n' "$1" >&2; exit 1; }

step "Prérequis"
command -v python3 >/dev/null || fail "python3 introuvable (Python 3.10 ou plus récent)."
command -v scons >/dev/null || python3 -m pip install --user scons || fail "échec de l'installation de SCons"
command -v scons >/dev/null || fail "scons introuvable après installation : ajouter ~/.local/bin au PATH."
command -v g++ >/dev/null || command -v clang++ >/dev/null || fail "compilateur C++ absent (Linux : sudo apt install build-essential ; macOS : xcode-select --install)."
[ -f godot-cpp/SConstruct ] || fail "godot-cpp absent : git submodule update --init --recursive"

case "$(uname -s)" in
  Darwin) PLATFORM=macos ;;
  Linux) PLATFORM=linux ;;
  *) fail "système non géré par ce script (utiliser build-windows.ps1 sous Windows)." ;;
esac
echo "Plateforme : $PLATFORM"
JOBS="$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)"

step "Compilation (debug puis release)"
for target in template_debug template_release; do
  echo "-- cible : $target"
  if [ "$PLATFORM" = macos ]; then
    scons platform=macos arch=universal precision=single target="$target" -j"$JOBS"
  else
    scons platform=linux arch=x86_64 precision=single target="$target" -j"$JOBS"
  fi
done

step "Vérification"
BIN="project/addons/godot-freed/bin/$PLATFORM"
if [ "$PLATFORM" = macos ]; then
  FILES="libgodot-freed.macos.template_debug.universal.dylib libgodot-freed.macos.template_release.universal.dylib"
else
  FILES="libgodot-freed.linux.template_debug.x86_64.so libgodot-freed.linux.template_release.x86_64.so"
fi
for f in $FILES; do
  [ -f "$BIN/$f" ] || fail "fichier manquant : $BIN/$f"
  echo "OK  $BIN/$f"
done
echo
echo "Compilation terminée. Ouvrir le dossier project/ dans Godot 4.3 ou plus récent."
