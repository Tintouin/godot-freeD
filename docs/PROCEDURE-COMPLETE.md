# Procédure complète : de ton PC à la release GitHub et au Godot Asset Store

Cette procédure suit l'ordre réel des opérations. Ne passe pas à l'étape suivante si la précédente n'est pas validée.

---

## 0. Prérequis

| Outil | Pour quoi | Où |
|---|---|---|
| Git | gérer le dépôt et le sous-module godot-cpp | git-scm.com |
| Compte GitHub | héberger le dépôt, lancer le CI, publier la release | github.com |
| Python 3.10+ | compiler (SCons) | python.org (cocher « Add to PATH ») |
| Visual Studio Build Tools 2022 | compilateur C++ Windows (charge « Développement Desktop en C++ ») | visualstudio.microsoft.com |
| Godot 4.3 ou plus récent | tester l'addon | godotengine.org |
| Compte Godot Asset Store | publier | store.godotengine.org |

---

## 1. Créer le dépôt GitHub

1. Sur github.com : **New repository**.
   - Nom : `godot-freed`
   - Visibilité : **Public** (obligatoire pour le lien du Store et les releases gratuites)
   - Ne pas cocher « Add a README », « .gitignore » ou « License » : le projet les contient déjà.
2. Noter l'URL, par exemple `https://github.com/<ton-pseudo>/godot-freed.git`.

---

## 2. Initialiser le dépôt sur ton PC

1. Dézipper `godot-freed.zip`. Tu obtiens un dossier `godot-freed`, qui contient le `SConstruct`, `src/`, `project/`, etc.
2. Ouvrir PowerShell dans ce dossier, puis :
   ```
   git init
   git branch -M main
   git remote add origin https://github.com/<ton-pseudo>/godot-freed.git
   ```
3. **Sous-module godot-cpp.** L'archive contient une copie de godot-cpp sans son historique Git. Il faut la remplacer par un vrai sous-module :
   ```
   rmdir /s /q godot-cpp
   git submodule add -b 4.3 https://github.com/godotengine/godot-cpp.git godot-cpp
   ```
   Si Git indique que `godot-cpp` existe déjà dans `.gitmodules`, ouvre `.gitmodules`, supprime la section `[submodule "godot-cpp"]` (les trois lignes), puis relance la commande `git submodule add`.
4. Vérifier : `git submodule status` doit afficher une ligne avec un hash pour `godot-cpp`.
5. Premier commit et envoi :
   ```
   git add .
   git commit -m "Initial import: Godot-FreeD 1.0.0"
   git push -u origin main
   ```

Les fichiers `*.dll`, `*.so`, `*.dylib` et les dossiers `bin/` ne sont pas versionnés (ils sont dans `.gitignore`). C'est voulu : le CI les produit.

---

## 3. Importer les icônes dans Godot

Les icônes sont dans `project/addons/godot-freed/icons/` (FreeDReceiver, FreeDCamera, FreeDSender, FreeDCodec) et `icon.svg` / `icon.png` à la racine de l'addon.

1. Ouvrir `project/` dans Godot 4.3+ (**Projet > Importer**, ou **Ouvrir**).
2. Dans le panneau **Système de fichiers**, ouvrir `addons/godot-freed/icons/`.
3. Sélectionner les quatre fichiers `.svg` (Ctrl + clic).
4. Dans le panneau **Import** (à côté de l'inspecteur) :
   - cocher **Editor > Scale with Editor Scale**,
   - cocher **Editor > Convert Colors with Editor Theme**,
   - cliquer **Reimport**.
5. Vérifier que Godot a créé un fichier `.svg.import` à côté de chaque SVG.

Ces deux options assurent que l'icône s'adapte au thème clair ou sombre de l'éditeur et aux écrans haute résolution.

---

## 4. Compiler sur ton PC (Windows)

Dans PowerShell, à la racine du dépôt (dossier qui contient `SConstruct`) :

```
python -m pip install scons
python -m SCons platform=windows precision=single target=template_debug
python -m SCons platform=windows precision=single target=template_release
```

Les deux DLL doivent apparaître dans `project\addons\godot-freed\bin\windows\` :
- `godot-freed.windows.template_debug.x86_64.dll`
- `godot-freed.windows.template_release.x86_64.dll`

`precision=single` est obligatoire : l'éditeur Godot standard est en simple précision.

Si la compilation échoue, copie les dernières lignes du log (celles qui contiennent `error`) et envoie-les.

---

## 5. Vérifier sur ton PC

1. Ouvrir `project/` dans Godot. Dans **Ajouter un nœud**, chercher « FreeD » : les quatre classes apparaissent **avec leur icône**.
2. Ouvrir `project/demo/demo.tscn` et lancer la scène (F6). Aucune erreur dans la Sortie.
3. Lancer le flux de test dans un terminal (dans le dossier du dépôt) :
   ```
   python tools\send_test_freed.py --port 40000 --seconds 30
   ```
   La caméra `Camera_1` doit se placer à (-45, 10, 0) m et regarder l'origine.
4. Tester la redondance : la démo a un port principal ; un second flux sur un autre port doit alimenter la même caméra, et couper la source doit afficher « entrée perdue » dans la Sortie.
5. Vérifier l'aide : clic droit sur `FreeDReceiver` > **Ouvrir la documentation** : le texte doit s'afficher en anglais.

Si l'un de ces points échoue, ne passe pas à la suite.

---

## 6. Lancer le CI (les trois systèmes)

1. Sur GitHub : **Actions** > **Build FreeDTool addon** > **Run workflow** > branche `main`.
2. Attendre la fin : six jobs de compilation (Windows, macOS, Linux, en debug et release), puis les tests Linux, puis l'assemblage.
3. Si un job échoue : ouvrir le job, lire la dernière étape en erreur, corriger, pousser, relancer.
4. Télécharger l'artefact **freedtool-addon** (c'est le zip assemblé ; le nom peut être `godot-freed-addon` selon la version du workflow).
5. Vérifier le contenu du zip. Il doit contenir :
   ```
   addons/godot-freed/godot-freed.gdextension
   addons/godot-freed/LICENSE.md
   addons/godot-freed/README.md
   addons/godot-freed/icon.png
   addons/godot-freed/icons/FreeDCodec.svg (et les trois autres)
   addons/godot-freed/bin/windows/   (deux DLL)
   addons/godot-freed/bin/macos/     (deux dylib)
   addons/godot-freed/bin/linux/     (deux so)
   ```
   Si un de ces éléments manque, ne publie pas : signale-le.

---

## 7. Tester l'archive du CI

Ouvrir un projet Godot **neuf**, dézipper l'archive dans son dossier `addons/` (le résultat doit être `addons/godot-freed/`), redémarrer Godot, et refaire le test de la section 5 (point 1 au minimum).

Tester sur **macOS** et **Linux** si tu peux. Sans machine macOS, la compilation et l'archive suffisent pour la release, mais signale-le dans la note de version.

---

## 8. Publier la release GitHub

1. Vérifier que `CHANGELOG.md` et `package.json` (ou le numéro de version) correspondent à `1.0.0`.
2. Créer le tag et l'envoyer :
   ```
   git tag v1.0.0
   git push origin v1.0.0
   ```
3. Le workflow se relance automatiquement avec le tag : il compile, teste, assemble et **crée la release** avec l'archive attachée.
4. Sur GitHub : **Releases** > `v1.0.0`. Vérifier la présence du zip `godot-freed-addon-1.0.0.zip`.

Ne jamais déplacer ou réutiliser un tag publié. Pour corriger, publier `v1.0.1`.

---

## 9. Publier sur le Godot Asset Store

1. Se connecter sur **store.godotengine.org** et créer un **éditeur** (publisher) : nom public et slug.
2. **Upload Asset** :
   - nom : `Godot-FreeD`
   - slug d'URL : `godot-freed`
   - type : **Addon**
3. Onglet **Overview / Settings** :
   - résumé et description : texte anglais de `docs/STORE-LISTING.md`,
   - licence : MIT (doit correspondre à `LICENSE.md`),
   - lien du dépôt : `https://github.com/<ton-pseudo>/godot-freed`,
   - lien des issues : `https://github.com/<ton-pseudo>/godot-freed/issues`,
   - tags : `freed`, `tracking`, `camera tracking`, `virtual studio`, `broadcast`, `udp`, `gdextension` (pas le nom de l'asset),
   - **icône 1:1** : `assets/icon.png` (256 × 256),
   - **vignette 16:9** : une **vraie capture** de l'éditeur (le Store interdit les visuels qui ne reflètent pas l'addon). Ne pas utiliser de montage.
4. **Déclaration d'usage de l'IA** : obligatoire. Indiquer qu'une partie du code a été écrite avec l'aide d'un modèle d'IA, sous la direction et la relecture de l'auteur.
5. Onglet **Versions** : uploader `godot-freed-addon-1.0.0.zip`, nom `1.0.0`, changelog (copier `CHANGELOG.md`), version minimale de Godot `4.3`.
6. **Submit**. La revue est manuelle : elle peut durer quelques jours. Si l'addon est refusé, le motif est indiqué et tu peux resoumettre.

---

## 10. Mettre à jour plus tard

1. Modifier le code, tester, corriger le `CHANGELOG.md`.
2. Choisir le numéro (SemVer) : `1.0.1` pour un correctif, `1.1.0` pour une fonctionnalité compatible, `2.0.0` pour un changement d'API.
3. Refaire les étapes 6 à 9 avec le nouveau tag. Sur le Store, chaque version est un nouvel upload dans l'onglet **Versions**.

---

## Dépannage

| Problème | Cause probable | Solution |
|---|---|---|
| Les classes n'apparaissent pas dans Godot | DLL absentes ou mauvais dossier | vérifier `addons/godot-freed/bin/windows/`, redémarrer Godot |
| Icônes absentes ou par défaut | section `[icons]` absente, nom de fichier différent, ou pas de réimport | vérifier `godot-freed.gdextension`, réimporter (étape 3) |
| `git submodule add` refuse | entrée `godot-cpp` déjà dans `.gitmodules` | supprimer la section du fichier, relancer |
| Le CI échoue sur un job Windows | version de SCons ou compilateur | lire le log du job, copier le message d'erreur |
| macOS refuse de charger la bibliothèque | quarantaine après téléchargement | `xattr -dr com.apple.quarantine <dossier>` |
| Le Store refuse l'archive | structure du zip incorrecte | vérifier que `addons/godot-freed/` est à la racine (étape 6.5) |
