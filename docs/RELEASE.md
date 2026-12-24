# Publier une version (1.0.0)

Ordre des étapes. Ne rien publier avant d'avoir validé les étapes 1 à 4.

## 1. Compiler et tester sur chaque système

- Lancer le workflow **Build Godot-FreeD addon** (Actions > Run workflow). Les trois systèmes doivent compiler sans erreur.
- Tester sur ton PC (Windows) avec l'archive produite :
  - ouvrir `project/demo/demo.tscn` (ou ta scène de test), lancer, vérifier l'absence d'erreur dans la Sortie ;
  - envoyer un flux de test (`python tools/send_test_freed.py --port 40000 --seconds 30`) et vérifier que la caméra se place à (-45, 10, 0) m ;
  - tester la redondance : un second port alimente la même caméra ; couper la source déclenche `source_lost`.
- macOS et Linux : tester au moins le chargement de l'addon dans un projet neuf.

Une version qui ne se charge pas sur un système ne doit pas être publiée pour ce système.

## 2. Vérifier les fichiers

- `LICENSE.md` à la racine et dans `addons/godot-freed/` : texte complet, année et titulaire du copyright (2026, Axel Catalano : à confirmer).
- `CHANGELOG.md` à jour pour la version.
- Version identique partout : `package.json` (1.0.0), `CHANGELOG.md`, nom du tag.

## 3. Icône et visuel

- Icône carrée : `assets/icon.png` (256 × 256). Elle est fournie, à remplacer si tu veux un autre visuel.
- Vignette 16 : 9 : une **vraie capture** de l'éditeur, qui montre le FreeDReceiver et une FreeDCamera. Ne pas montrer d'interface ou de fonctionnalité qui n'existe pas dans l'addon.

## 4. Publier la version

1. Créer le tag : `git tag v1.0.0` puis `git push origin v1.0.0`.
2. Le workflow compile, teste, assemble l'archive `godot-freed-addon-1.0.0.zip` et crée la **GitHub Release** avec l'archive attachée.
3. Télécharger l'archive depuis la release, et la vérifier : elle doit contenir `addons/godot-freed/` à la racine.

## 5. Publier sur le Godot Asset Store

Sur store.godotengine.org (compte à créer) :
1. **Upload Asset** : choisir le nom de l'asset (`Godot-FreeD`) et l'URL (`godot-freed`), puis le type **Addon**.
2. Onglet **Overview / Settings** : texte de `docs/STORE-LISTING.md`, licence MIT, lien du dépôt, lien des issues, tags, icône, vignette 16:9.
3. **Déclaration d'usage de l'IA** : à remplir. Une partie du code a été écrite avec l'aide d'un modèle d'IA ; la déclarer est obligatoire.
4. Onglet **Versions** : uploader `godot-freed-addon-1.0.0.zip`, nom de version `1.0.0`, changelog, version minimale de Godot `4.3`.
5. **Submit** : la revue est manuelle et peut prendre quelques jours.

## Règles à respecter (résumé)

- L'addon doit fonctionner dans la version de Godot indiquée (4.3 minimum).
- Aucune dépendance à un sous-module dans l'archive : c'est le cas, les bibliothèques sont compilées avant l'archivage.
- Les avertissements de script doivent être corrigés (l'addon n'a pas de script, la démo doit rester sans avertissement).
- Ne jamais publier une version qui n'a pas été testée sur le système concerné.

## Mettre à jour

Passer la version (`1.0.1` pour un correctif, `1.1.0` pour une fonctionnalité compatible, `2.0.0` pour une rupture d'API), mettre à jour le changelog, puis refaire les étapes 1 à 5. Chaque version est un nouvel upload sur le Store.
