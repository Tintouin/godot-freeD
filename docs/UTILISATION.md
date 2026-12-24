# Utiliser Godot-FreeD dans Godot

Godot-FreeD reçoit n'importe quel flux **FreeD D1** (29 octets en UDP) : caméra trackée, système de tracking,
autre logiciel, ou le générateur Godot-FreeD.

## Principe en une phrase

Un **FreeDReceiver** écoute le flux. Les **FreeDCamera** placées **sous** lui reçoivent les poses de leur Camera ID.

```
Main            (FreeDReceiver)   port 40000, adresse *, redondance optionnelle
├── Cam_1       (FreeDCamera)     camera_id 1
└── Cam_2       (FreeDCamera)     camera_id 2
```

Aucun script n'est nécessaire pour ce cas courant.

## 1. Installer l'addon

Copier le dossier `godot-freed/` (le `.gdextension` et `bin/`) dans `addons/` du projet, puis redémarrer Godot.
Les classes `FreeDReceiver`, `FreeDCamera`, `FreeDSender` et `FreeDCodec` apparaissent dans **Ajouter un nœud**.

## 2. Construire la scène

1. **Scène > Nouvelle scène** : racine **Node3D**.
2. Ajouter un **FreeDReceiver** enfant de la racine. Dans l'inspecteur :
   - **Port** : `40000`
   - **Bind Address** : `*`
   - **Auto Start** : coché
3. Ajouter une **FreeDCamera** enfant du **FreeDReceiver** (et non de la racine). Dans l'inspecteur :
   - **Camera Id** : `1`
   - **Min Focal Mm** / **Max Focal Mm** : focales extrêmes de la caméra trackée (ex. `18` et `100`)
   - **Sensor Width Mm** : largeur du capteur réel (ex. `36`)
4. Pour une seconde caméra, ajouter une autre **FreeDCamera** sous le même récepteur, avec un autre Camera Id.
5. Pour basculer la caméra affichée, utiliser le nœud **Camera3D** standard : cocher **Current** sur la caméra voulue
   (ou appeler `make_current()` depuis un script). Les FreeDCamera sont des Camera3D, donc elles s'utilisent comme les autres.

Les noms des nœuds n'ont aucune importance : c'est la hiérarchie qui compte.

## 3. Redondance (entrée double)

Si la source envoie le même flux sur deux ports ou adresses, renseigner l'entrée de redondance sur le même
FreeDReceiver :

| Propriété | Exemple | Rôle |
|---|---|---|
| Redundant Port | `40002` | second port d'écoute (`0` = désactivé) |
| Redundant Address | `*` | adresse d'écoute de la redondance |
| Source Timeout | `0.5` | silence toléré avant de déclarer une entrée perdue |

Les deux entrées alimentent les mêmes caméras. Si une entrée se tait plus longtemps que `Source Timeout`,
le signal `source_lost` est émis ; quand elle reprend, `source_restored` est émis.

## 4. Brancher la source

Dans le système qui envoie le FreeD :
- **destination** : IP du PC qui fait tourner Godot (ou `127.0.0.1` si même PC),
- **port** : `40000`,
- **Camera ID** : celui de la FreeDCamera,
- **protocole** : FreeD D1.

**Lancer Godot avant la source.** Un paquet envoyé avant l'ouverture du port est perdu.

## 5. Vérifier

Lancer la scène (F5). Pour un test sans source réelle, depuis le dépôt :
`python3 tools/send_test_freed.py --port 40000 --seconds 30` envoie une caméra fixe, ID 1 : la caméra doit se placer
à (-45, 10, 0) m et regarder l'origine.

Compteurs et état, lisibles depuis un script :

| Méthode | Retour |
|---|---|
| `is_source_alive("primary")` | vrai si l'entrée principale reçoit |
| `get_source_packet_count("redundant")` | nombre de paquets valides reçus |
| `get_source_invalid_count("primary")` | nombre de paquets rejetés |
| `get_source_age_ms("primary")` | millisecondes depuis le dernier paquet (`-1` si jamais) |
| `get_pose(1)` | dernière pose de l'ID 1 (dictionnaire : `position`, `rotation_deg`, `pan`, `tilt`, `roll`, `zoom`, `focus`) |

## 6. Calibrer selon la source

L'addon suppose la convention FreeD courante : **X droite, Y avant, Z haut**, positions en millimètres,
angles en degrés, pan 0 = direction avant. Si la caméra n'est pas au bon endroit ou dans le mauvais sens,
la différence vient en général de la convention de la source, pas de l'addon.

Pour une convention différente, connecter le signal `pose_received(camera_id, pose)` et faire sa propre conversion,
puis désactiver la conversion automatique n'est pas nécessaire : il suffit de placer la caméra manuellement
ou d'utiliser le signal sur une autre caméra.

Pour la lentille : `Min Focal Mm` et `Max Focal Mm` doivent correspondre à la source. Le zoom reçu (0 à 65535)
est supposé linéaire entre ces deux bornes.

## 7. Dépannage

| Symptôme | Cause probable | Action |
|---|---|---|
| « impossible d'écouter le port » | port déjà utilisé | fermer l'autre programme ou changer le port |
| `paquets` à 0 | pare-feu, IP ou port | autoriser Godot en UDP entrant, vérifier l'IP de destination |
| Caméra immobile | mauvais Camera Id | comparer l'ID de la source et celui de la FreeDCamera |
| Caméra non affichée | pas de caméra courante | cocher **Current** sur la caméra voulue |
| Avertissement « plusieurs caméras ont le Camera ID » | deux FreeDCamera même ID | changer l'un des deux |
| Message « Source perdue » | entrée silencieuse | vérifier la source et la redondance |
| Zoom ou champ de vision faux | focales ou capteur incorrects | renseigner les bonnes valeurs sur la FreeDCamera |
| Caméra mal orientée | convention d'axes | voir section 6 |

## Pour aller plus loin

- `FreeDSender` envoie une caméra Godot vers une destination :
  `sender.set_destination("192.168.1.50", 40000)` puis `sender.send_camera($Camera3D, 1, 18.0, 100.0, 36.0, 0)`.
- `FreeDCodec` fournit l'encodage et le décodage bruts.
