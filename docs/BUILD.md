# Compiler l'addon (sans ligne de commande)

Le dépôt contient un workflow GitHub Actions qui compile l'addon pour Windows, macOS et Linux.

1. Pousser le dépôt sur GitHub, avec ses sous-modules (godot-cpp).
2. Onglet **Actions** > **Build Godot-FreeD addon** > **Run workflow**.
3. Une fois terminé, télécharger l'artefact **godot-freed-addon** (un zip).
4. Décompresser et suivre `docs/INSTALL-GODOT.md`.

Pour une compilation locale (facultatif) : `git submodule update --init --recursive`, puis
`scons platform=linux target=template_debug` (ou `windows`, `macos`). Le résultat est copié dans
`project/addons/godot-freed/bin/<plateforme>/`.
