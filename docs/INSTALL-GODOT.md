# Installer Godot-FreeD dans Godot 4.3+

1. Copier le dossier `godot-freed/` dans `addons/` de ton projet (le créer s'il n'existe pas).
2. Redémarrer Godot. Aucune activation n'est nécessaire.
3. Dans **Ajouter un nœud** : `FreeDReceiver`, `FreeDCamera`, `FreeDSender`, `FreeDCodec`.

Ce dossier contient :
```
godot-freed/
├── godot-freed.gdextension
└── bin/
    ├── linux/     libgodot-freed.linux.template_debug.x86_64.so
    ├── windows/   godot-freed.windows.template_debug.x86_64.dll, ...template_release...dll
    └── macos/     libgodot-freed.macos.template_*.universal.dylib
```

Utilisation : voir `UTILISATION.md`.
